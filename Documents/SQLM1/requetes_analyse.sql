-- ============================================
-- REQUÊTES D'ANALYSE - Système SAPHIR
-- ============================================

-- Mode d'affichage
.mode column
.headers on

-- ============================================
-- 1. VUE D'ENSEMBLE DES POSTES
-- ============================================

-- Tous les postes avec leur service et statut
SELECT 
    P.numero_poste AS "N° Poste",
    P.intitule AS "Intitulé",
    S.nom_service AS "Service",
    P.salaire_propose AS "Salaire proposé",
    CASE WHEN P.est_ouvert = 1 THEN 'Ouvert' ELSE 'Fermé' END AS "Statut",
    CASE WHEN P.est_pourvu = 1 THEN 'Pourvu' ELSE 'Non pourvu' END AS "Pourvu",
    P.etape_en_cours AS "Étape"
FROM Poste P
JOIN Service S ON P.service_id = S.id
ORDER BY P.date_publication DESC;

-- ============================================
-- 2. COMPÉTENCES REQUISES PAR POSTE
-- ============================================

-- Détail des compétences pour le poste "Développeur Python Junior"
SELECT 
    P.intitule AS "Poste",
    C.nom_competence AS "Compétence",
    PC.priorite AS "Priorité",
    PC.niveau_minimum AS "Niveau min",
    CASE 
        WHEN PC.priorite = 1 THEN 'Indispensable'
        ELSE 'Secondaire'
    END AS "Importance"
FROM Poste P
JOIN PosteCompetence PC ON P.id = PC.poste_id
JOIN Competence C ON PC.competence_id = C.id
WHERE P.numero_poste = 'P2025-001'
ORDER BY PC.priorite, C.nom_competence;

-- ============================================
-- 3. CANDIDATURES PAR POSTE
-- ============================================

-- Vue d'ensemble des candidatures avec statut
SELECT 
    P.numero_poste AS "Poste",
    P.intitule AS "Intitulé poste",
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    Cd.date_candidature AS "Date candidature",
    Cd.etape_atteinte AS "Étape",
    Cd.statut AS "Statut",
    Cd.classement AS "Classement"
FROM Candidature Cd
JOIN Poste P ON Cd.poste_id = P.id
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
ORDER BY P.numero_poste, Cd.classement;

-- ============================================
-- 4. COMPÉTENCES DES CANDIDATS VS REQUISES
-- ============================================

-- Vérifier l'adéquation candidat/poste
SELECT 
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    C.nom_competence AS "Compétence",
    PC.niveau_minimum AS "Niveau requis",
    CC.niveau AS "Niveau candidat",
    PC.priorite AS "Priorité",
    CASE 
        WHEN CC.est_validee = 1 THEN '✓ Validée'
        WHEN CC.est_validee = 0 THEN '✗ Invalidée'
        ELSE '? Non évaluée'
    END AS "Validation"
FROM Candidature Cd
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
JOIN Poste P ON Cd.poste_id = P.id
JOIN PosteCompetence PC ON P.id = PC.poste_id
LEFT JOIN CandidatCompetence CC ON Ca.id = CC.candidat_id AND PC.competence_id = CC.competence_id
WHERE P.numero_poste = 'P2025-001'
ORDER BY Ca.nom, PC.priorite;

-- ============================================
-- 5. ENTRETIENS PROGRAMMÉS
-- ============================================

-- Liste des entretiens avec recruteurs
SELECT 
    E.id AS "ID",
    datetime(E.date_entretien) AS "Date/Heure",
    E.duree_minutes AS "Durée (min)",
    E.etape AS "Étape",
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    P.intitule AS "Poste",
    GROUP_CONCAT(Em.nom || ' ' || Em.prenom, ', ') AS "Recruteurs",
    E.avis AS "Avis"
FROM Entretien E
JOIN Candidature Cd ON E.candidature_id = Cd.id
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
JOIN Poste P ON Cd.poste_id = P.id
JOIN EntretienRecruteur ER ON E.id = ER.entretien_id
JOIN Employe Em ON ER.employe_id = Em.id
GROUP BY E.id
ORDER BY E.date_entretien;

-- ============================================
-- 6. STATISTIQUES DE RECRUTEMENT
-- ============================================

-- Nombre de candidatures par poste
SELECT 
    P.numero_poste AS "N° Poste",
    P.intitule AS "Intitulé",
    COUNT(Cd.id) AS "Nb candidatures",
    SUM(CASE WHEN Cd.statut = 'recruter' THEN 1 ELSE 0 END) AS "À recruter",
    SUM(CASE WHEN Cd.statut = 'ne pas recruter' THEN 1 ELSE 0 END) AS "Refusés",
    SUM(CASE WHEN Cd.statut = 'poursuivre' THEN 1 ELSE 0 END) AS "En cours"
FROM Poste P
LEFT JOIN Candidature Cd ON P.id = Cd.poste_id
GROUP BY P.id
ORDER BY P.numero_poste;

-- ============================================
-- 7. CANDIDATS RETENUS
-- ============================================

-- Liste des candidats à qui une offre a été faite
SELECT 
    Ca.nom || ' ' || Ca.prenom AS "Candidat",
    P.numero_poste AS "Poste",
    P.intitule AS "Intitulé",
    O.salaire_offert AS "Salaire offert",
    O.date_offre AS "Date offre",
    COALESCE(O.reponse, 'En attente') AS "Réponse",
    O.date_reponse AS "Date réponse"
FROM Offre O
JOIN Candidature Cd ON O.candidature_id = Cd.id
JOIN Candidat Ca ON Cd.candidat_id = Ca.id
JOIN Poste P ON Cd.poste_id = P.id
ORDER BY O.date_offre DESC;

-- ============================================
-- 8. ANALYSE DES RECRUTEURS
-- ============================================

-- Nombre d'entretiens menés par recruteur
SELECT 
    Em.nom || ' ' || Em.prenom AS "Recruteur",
    Em.intitule_poste AS "Poste",
    S.nom_service AS "Service",
    COUNT(DISTINCT ER.entretien_id) AS "Nb entretiens menés"
FROM Employe Em
LEFT JOIN EntretienRecruteur ER ON Em.id = ER.employe_id
LEFT JOIN Service S ON Em.service_id = S.id
GROUP BY Em.id
ORDER BY "Nb entretiens menés" DESC;

-- ============================================
-- 9. DURÉE MOYENNE DE RECRUTEMENT
-- ============================================

-- Durée entre publication et recrutement (pour postes pourvus)
SELECT 
    P.numero_poste AS "Poste",
    P.intitule AS "Intitulé",
    P.date_publication AS "Date publication",
    O.date_offre AS "Date offre acceptée",
    julianday(O.date_offre) - julianday(P.date_publication) AS "Délai (jours)"
FROM Poste P
JOIN Candidature Cd ON P.id = Cd.poste_id
JOIN Offre O ON Cd.id = O.candidature_id
WHERE O.reponse = 'acceptée'
ORDER BY "Délai (jours)";

-- ============================================
-- 10. POSTES DIFFICILES À POURVOIR
-- ============================================

-- Postes avec peu de candidats ou beaucoup de refus
SELECT 
    P.numero_poste AS "Poste",
    P.intitule AS "Intitulé",
    julianday('now') - julianday(P.date_publication) AS "Jours ouverts",
    COUNT(Cd.id) AS "Candidatures",
    SUM(CASE WHEN Cd.statut = 'ne pas recruter' THEN 1 ELSE 0 END) AS "Refusés",
    CASE WHEN P.est_pourvu = 1 THEN 'OUI' ELSE 'NON' END AS "Pourvu"
FROM Poste P
LEFT JOIN Candidature Cd ON P.id = Cd.poste_id
WHERE P.est_ouvert = 1 OR P.est_pourvu = 0
GROUP BY P.id
ORDER BY "Jours ouverts" DESC;
