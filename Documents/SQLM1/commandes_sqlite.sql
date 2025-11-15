-- ============================================
-- COMMANDES SQLITE UTILES
-- ============================================

-- Afficher toutes les tables
.tables

-- Afficher le schéma d'une table
.schema Animal

-- Afficher tous les schémas
.schema

-- Mode d'affichage en colonnes avec en-têtes
.mode column
.headers on

-- ============================================
-- EXEMPLES DE JOINTURES
-- ============================================

-- INNER JOIN : Races avec leurs espèces
SELECT 
    Race.nom_race AS Race,
    Espece.nom_espece AS Espèce,
    Espece.description AS Description
FROM Race
INNER JOIN Espece ON Race.espece_id = Espece.id
ORDER BY Espece.nom_espece;

-- LEFT JOIN : Espèces et nombre de races (même si 0)
SELECT 
    Espece.nom_espece AS Espèce,
    COUNT(Race.id) AS "Nombre de races"
FROM Espece
LEFT JOIN Race ON Espece.id = Race.espece_id
GROUP BY Espece.nom_espece;

-- ============================================
-- REQUÊTES AVANCÉES SUR LA TABLE ANIMAL
-- ============================================

-- Statistiques par espèce
SELECT 
    espece AS Espèce,
    COUNT(*) AS Total,
    SUM(CASE WHEN sexe = 'M' THEN 1 ELSE 0 END) AS Mâles,
    SUM(CASE WHEN sexe = 'F' THEN 1 ELSE 0 END) AS Femelles,
    SUM(CASE WHEN nom IS NOT NULL THEN 1 ELSE 0 END) AS "Avec nom"
FROM Animal
GROUP BY espece
ORDER BY Total DESC;

-- Les 10 animaux les plus âgés avec calcul de l'âge
SELECT 
    nom AS Nom,
    espece AS Espèce,
    DATE(date_naissance) AS "Date naissance",
    CAST((julianday('now') - julianday(date_naissance)) / 365.25 AS INTEGER) AS "Âge (ans)"
FROM Animal
WHERE nom IS NOT NULL
ORDER BY date_naissance ASC
LIMIT 10;

-- Animaux nés après 2009 avec un nom
SELECT 
    nom AS Nom,
    espece AS Espèce,
    sexe AS Sexe,
    DATE(date_naissance) AS "Né le"
FROM Animal
WHERE nom IS NOT NULL 
  AND date_naissance >= '2009-01-01'
ORDER BY date_naissance DESC;

-- Compter les animaux par année de naissance
SELECT 
    strftime('%Y', date_naissance) AS Année,
    COUNT(*) AS "Nombre d'animaux"
FROM Animal
GROUP BY Année
ORDER BY Année DESC;

-- Rechercher un animal par nom (exemple avec LIKE)
SELECT 
    id,
    nom,
    espece,
    sexe,
    DATE(date_naissance) as "Date naissance",
    commentaires
FROM Animal
WHERE nom LIKE '%rou%'
ORDER BY nom;

-- Animaux avec des commentaires
SELECT 
    nom,
    espece,
    commentaires
FROM Animal
WHERE commentaires IS NOT NULL
ORDER BY nom;
