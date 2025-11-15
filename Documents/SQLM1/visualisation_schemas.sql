-- ============================================
-- VISUALISATION DES SCHÉMAS ET JOINTURES
-- Base de données SAPHIR
-- ============================================

-- ============================================
-- 1. AFFICHER TOUS LES SCHÉMAS
-- ============================================

.schema

-- ============================================
-- 2. AFFICHER LES CLÉS ÉTRANGÈRES DE CHAQUE TABLE
-- ============================================

-- Voir les relations de la table Poste
PRAGMA foreign_key_list(Poste);

-- Voir les relations de la table Candidature
PRAGMA foreign_key_list(Candidature);

-- Voir les relations de la table Entretien
PRAGMA foreign_key_list(Entretien);

-- Voir les relations de toutes les tables avec clés étrangères
PRAGMA foreign_key_list(PosteCompetence);
PRAGMA foreign_key_list(CandidatCompetence);
PRAGMA foreign_key_list(EmployeCompetence);
PRAGMA foreign_key_list(EntretienRecruteur);
PRAGMA foreign_key_list(Offre);
PRAGMA foreign_key_list(Employe);

-- ============================================
-- 3. INFORMATIONS SUR LES COLONNES
-- ============================================

-- Colonnes de chaque table (pk = 1 pour clé primaire)
PRAGMA table_info(Poste);
PRAGMA table_info(Candidat);
PRAGMA table_info(Candidature);
PRAGMA table_info(Entretien);

-- ============================================
-- 4. LISTER TOUTES LES TABLES
-- ============================================

.tables

-- ============================================
-- 5. CARTE DES RELATIONS (requête SQL)
-- ============================================

-- Cette requête affiche toutes les clés étrangères de la base
SELECT 
    m.name AS "Table Source",
    p.id AS "FK ID",
    p."table" AS "Table Référencée",
    p."from" AS "Colonne Source",
    p."to" AS "Colonne Référencée"
FROM sqlite_master m
JOIN pragma_foreign_key_list(m.name) p 
WHERE m.type = 'table' 
  AND m.name NOT LIKE 'sqlite_%'
ORDER BY m.name, p.id;

-- ============================================
-- 6. EXEMPLES DE JOINTURES POSSIBLES
-- ============================================

-- JOINTURE 1: Poste → Service
SELECT P.intitule, S.nom_service
FROM Poste P
JOIN Service S ON P.service_id = S.id;

-- JOINTURE 2: Poste → TypePoste
SELECT P.intitule, T.intitule AS type, T.salaire_min, T.salaire_max
FROM Poste P
JOIN TypePoste T ON P.type_poste_id = T.id;

-- JOINTURE 3: Poste → Candidat recruté
SELECT P.intitule, C.nom || ' ' || C.prenom AS candidat_recrute
FROM Poste P
LEFT JOIN Candidat C ON P.candidat_recrute_id = C.id
WHERE P.est_pourvu = 1;

-- JOINTURE 4: Poste → PosteCompetence → Competence
SELECT P.intitule AS Poste, Comp.nom_competence, PC.priorite, PC.niveau_minimum
FROM Poste P
JOIN PosteCompetence PC ON P.id = PC.poste_id
JOIN Competence Comp ON PC.competence_id = Comp.id;

-- JOINTURE 5: Candidature → Candidat + Poste
SELECT 
    Cand.nom || ' ' || Cand.prenom AS Candidat,
    P.intitule AS Poste,
    Cd.statut
FROM Candidature Cd
JOIN Candidat Cand ON Cd.candidat_id = Cand.id
JOIN Poste P ON Cd.poste_id = P.id;

-- JOINTURE 6: Candidat → CandidatCompetence → Competence
SELECT 
    Cand.nom || ' ' || Cand.prenom AS Candidat,
    Comp.nom_competence AS Competence,
    CC.niveau
FROM Candidat Cand
JOIN CandidatCompetence CC ON Cand.id = CC.candidat_id
JOIN Competence Comp ON CC.competence_id = Comp.id;

-- JOINTURE 7: Entretien → Candidature → Candidat + Poste
SELECT 
    E.date_entretien,
    Cand.nom || ' ' || Cand.prenom AS Candidat,
    P.intitule AS Poste,
    E.avis
FROM Entretien E
JOIN Candidature Cd ON E.candidature_id = Cd.id
JOIN Candidat Cand ON Cd.candidat_id = Cand.id
JOIN Poste P ON Cd.poste_id = P.id;

-- JOINTURE 8: Entretien → EntretienRecruteur → Employe
SELECT 
    E.id AS entretien_id,
    Emp.nom || ' ' || Emp.prenom AS Recruteur,
    Emp.intitule_poste
FROM Entretien E
JOIN EntretienRecruteur ER ON E.id = ER.entretien_id
JOIN Employe Emp ON ER.employe_id = Emp.id;

-- JOINTURE 9: Employe → Service
SELECT Emp.nom, Emp.prenom, S.nom_service
FROM Employe Emp
JOIN Service S ON Emp.service_id = S.id;

-- JOINTURE 10: Employe → EmployeCompetence → Competence
SELECT 
    Emp.nom || ' ' || Emp.prenom AS Recruteur,
    Comp.nom_competence AS "Peut juger"
FROM Employe Emp
JOIN EmployeCompetence EC ON Emp.id = EC.employe_id
JOIN Competence Comp ON EC.competence_id = Comp.id;

-- JOINTURE 11: Offre → Candidature → Candidat + Poste
SELECT 
    Cand.nom || ' ' || Cand.prenom AS Candidat,
    P.intitule AS Poste,
    O.salaire_offert,
    O.reponse
FROM Offre O
JOIN Candidature Cd ON O.candidature_id = Cd.id
JOIN Candidat Cand ON Cd.candidat_id = Cand.id
JOIN Poste P ON Cd.poste_id = P.id;

-- ============================================
-- 7. JOINTURE COMPLEXE (5+ tables)
-- ============================================

-- Entretien complet avec toutes les infos liées
SELECT 
    E.id AS "ID Entretien",
    E.date_entretien AS "Date",
    E.etape AS "Étape",
    Cand.nom || ' ' || Cand.prenom AS "Candidat",
    P.numero_poste AS "N° Poste",
    P.intitule AS "Poste",
    S.nom_service AS "Service",
    GROUP_CONCAT(Emp.nom || ' ' || Emp.prenom, ', ') AS "Recruteurs",
    E.avis AS "Avis",
    E.justificatif AS "Justificatif"
FROM Entretien E
JOIN Candidature Cd ON E.candidature_id = Cd.id
JOIN Candidat Cand ON Cd.candidat_id = Cand.id
JOIN Poste P ON Cd.poste_id = P.id
JOIN Service S ON P.service_id = S.id
JOIN EntretienRecruteur ER ON E.id = ER.entretien_id
JOIN Employe Emp ON ER.employe_id = Emp.id
GROUP BY E.id;

-- ============================================
-- 8. GRAPHE DES RELATIONS (ASCII)
-- ============================================

/*
┌─────────────────────────────────────────────────────────────────┐
│                   DIAGRAMME DES RELATIONS                       │
└─────────────────────────────────────────────────────────────────┘

                         ┌───────────────┐
                         │   Service     │
                         ├───────────────┤
                    ┌────│ id (PK)       │◄────┐
                    │    │ nom_service   │     │
                    │    └───────────────┘     │
                    │                          │
                    │                          │
         ┌──────────▼──────────┐     ┌─────────┴────────┐
         │      Poste          │     │    Employe       │
         ├─────────────────────┤     ├──────────────────┤
    ┌────│ id (PK)             │     │ id (PK)          │
    │    │ numero_poste        │     │ nom, prenom      │
    │    │ service_id (FK)     │     │ service_id (FK)  │
    │    │ type_poste_id (FK)  │     │ intitule_poste   │
    │    │ candidat_recrute_id │◄──┐ └────────┬─────────┘
    │    └─────────┬───────────┘   │          │
    │              │               │          │
    │              │               │          │
    │    ┌─────────▼────────┐      │          │
    │    │ PosteCompetence  │      │          │
    │    ├──────────────────┤      │    ┌─────▼──────────┐
    │    │ poste_id (FK)    │      │    │EmployeComp.    │
    │    │ competence_id    │──┐   │    ├────────────────┤
    │    │ priorite         │  │   │    │ employe_id (FK)│
    │    │ niveau_minimum   │  │   │    │ competence_id  │
    │    └──────────────────┘  │   │    └────────┬───────┘
    │                          │   │             │
    │    ┌──────────────┐      │   │             │
    │    │  Competence  │◄─────┼───┴─────────────┘
    │    ├──────────────┤      │
    │    │ id (PK)      │◄─────┘
    │    │ nom_comp.    │
    │    │ codification │◄─────┐
    │    └──────────────┘      │
    │                          │
    │    ┌──────────────┐      │
    │    │  Candidat    │      │
    ├────│ id (PK)      │      │
    │    │ nom, prenom  │      │
    │    │ telephone    │      │
    │    └──────┬───────┘      │
    │           │              │
    │    ┌──────▼──────────┐   │
    │    │ CandidatComp.   │   │
    │    ├─────────────────┤   │
    │    │ candidat_id(FK) │   │
    │    │ competence_id   │───┘
    │    │ niveau          │
    │    │ est_validee     │
    │    └─────────────────┘
    │
    │    ┌─────────────────┐
    │    │  Candidature    │
    ├────│ id (PK)         │
    │    │ candidat_id(FK) │
    └────│ poste_id (FK)   │
         │ statut          │
         │ classement      │
         └────────┬────────┘
                  │
         ┌────────▼────────┐
         │   Entretien     │
         ├─────────────────┤
    ┌────│ id (PK)         │
    │    │ candidature_id  │
    │    │ etape           │
    │    │ date_entretien  │
    │    │ avis            │
    │    └────────┬────────┘
    │             │
    │    ┌────────▼────────────┐
    │    │EntretienRecruteur   │
    │    ├─────────────────────┤
    └────│ entretien_id (FK)   │
         │ employe_id (FK)     │──┐
         └─────────────────────┘  │
                                  │
         ┌─────────────────┐      │
         │     Offre       │      │
         ├─────────────────┤      │
         │ id (PK)         │      │
         │ candidature_id  │      │
         │ salaire_offert  │      │
         │ reponse         │      │
         └─────────────────┘      │
                                  │
         ┌─────────────────┐      │
         │   TypePoste     │      │
         ├─────────────────┤      │
         │ id (PK)         │      │
         │ intitule        │      │
         │ salaire_min     │      │
         │ salaire_max     │      │
         └─────────────────┘      │

LÉGENDE:
────  Relation 1-N (One-to-Many)
PK    Primary Key (Clé Primaire)
FK    Foreign Key (Clé Étrangère)
*/
