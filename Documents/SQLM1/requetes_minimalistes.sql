-- ============================================
-- REQUÊTES ESSENTIELLES - Modèle Minimaliste
-- ============================================

.mode column
.headers on

-- 1. Vue d'ensemble des postes
SELECT 
    numero AS "N° Poste",
    intitule AS "Intitulé",
    CASE WHEN est_ouvert = 1 THEN 'Ouvert' ELSE 'Fermé' END AS "Statut",
    CASE WHEN est_pourvu = 1 THEN 'Pourvu' ELSE 'Non pourvu' END AS "Pourvu",
    etape_en_cours AS "Étape"
FROM Poste;

-- 2. Compétences requises par poste
SELECT 
    P.intitule AS "Poste",
    C.nom AS "Compétence",
    PC.priorite AS "Priorité",
    PC.niveau_min AS "Niveau min",
    CASE WHEN PC.priorite = 1 THEN 'Indispensable' ELSE 'Secondaire' END AS "Importance"
FROM Poste P
JOIN PosteCompetence PC ON P.id = PC.poste_id
JOIN Competence C ON PC.competence_id = C.id
ORDER BY P.intitule, PC.priorite;

-- 3. Candidatures en cours
SELECT 
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    P.intitule AS "Poste",
    Cd.etape_atteinte AS "Étape",
    Cd.statut AS "Statut",
    Cd.classement AS "Classement"
FROM Candidature Cd
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
JOIN Poste P ON Cd.poste_id = P.id
WHERE Cd.est_clos = 0
ORDER BY P.numero, Cd.classement;

-- 4. Entretiens avec recruteurs
SELECT 
    E.date_heure AS "Date/Heure",
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    P.intitule AS "Poste",
    E.etape AS "Étape",
    GROUP_CONCAT(R.nom || ' ' || R.prenom, ', ') AS "Recruteurs",
    E.avis AS "Avis"
FROM Entretien E
JOIN Candidature Cd ON E.candidature_id = Cd.id
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
JOIN Poste P ON Cd.poste_id = P.id
JOIN EntretienRecruteur ER ON E.id = ER.entretien_id
JOIN Recruteur R ON ER.recruteur_id = R.id
GROUP BY E.id
ORDER BY E.date_heure;

-- 5. Compétences des candidats vs requises
SELECT 
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    C.nom AS "Compétence",
    PC.niveau_min AS "Requis",
    CC.niveau AS "Possédé",
    CASE 
        WHEN CC.est_validee = 1 THEN '✓ Validée'
        WHEN CC.est_validee = 0 THEN '✗ Invalidée'
        ELSE '? Non évaluée'
    END AS "Validation"
FROM Candidature Cd
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
JOIN Poste P ON Cd.poste_id = P.id
JOIN PosteCompetence PC ON P.id = PC.poste_id
LEFT JOIN CandidatCompetence CC ON Ca.id = CC.candidat_id 
    AND PC.competence_id = CC.competence_id
JOIN Competence C ON PC.competence_id = C.id
ORDER BY Ca.nom, PC.priorite;

-- 6. Statistiques par poste
SELECT 
    P.intitule AS "Poste",
    COUNT(Cd.id) AS "Candidatures",
    SUM(CASE WHEN Cd.statut = 'recruter' THEN 1 ELSE 0 END) AS "À recruter",
    SUM(CASE WHEN Cd.statut = 'poursuivre' THEN 1 ELSE 0 END) AS "En cours",
    SUM(CASE WHEN Cd.statut = 'ne pas recruter' THEN 1 ELSE 0 END) AS "Refusés"
FROM Poste P
LEFT JOIN Candidature Cd ON P.id = Cd.poste_id
GROUP BY P.id;

-- 7. Recruteurs et leurs compétences
SELECT 
    R.nom || ' ' || R.prenom AS "Recruteur",
    R.intitule_poste AS "Poste",
    GROUP_CONCAT(C.nom, ', ') AS "Compétences évaluables"
FROM Recruteur R
LEFT JOIN RecruteurCompetence RC ON R.id = RC.recruteur_id
LEFT JOIN Competence C ON RC.competence_id = C.id
GROUP BY R.id;

-- 8. Candidats classés pour recrutement
SELECT 
    P.intitule AS "Poste",
    Cd.classement AS "Rang",
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    Ca.telephone AS "Téléphone"
FROM Candidature Cd
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
JOIN Poste P ON Cd.poste_id = P.id
WHERE Cd.statut = 'recruter'
ORDER BY P.numero, Cd.classement;
