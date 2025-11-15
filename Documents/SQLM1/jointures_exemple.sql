-- SQLite - Exemple avec jointures

-- Table des espèces (normalisation)
CREATE TABLE IF NOT EXISTS Espece (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom_espece VARCHAR(40) NOT NULL UNIQUE,
  description TEXT
);

-- Table des propriétaires
CREATE TABLE IF NOT EXISTS Proprietaire (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(50) NOT NULL,
  prenom VARCHAR(50) NOT NULL,
  adresse TEXT,
  telephone VARCHAR(20)
);

-- Table des races
CREATE TABLE IF NOT EXISTS Race (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom_race VARCHAR(50) NOT NULL,
  espece_id INTEGER NOT NULL,
  FOREIGN KEY (espece_id) REFERENCES Espece(id)
);

-- Insertion des espèces
INSERT OR IGNORE INTO Espece (nom_espece, description) VALUES
('chien', 'Mammifère domestique carnivore'),
('chat', 'Mammifère domestique félin'),
('tortue', 'Reptile à carapace'),
('perroquet', 'Oiseau tropical');

-- Insertion des races
INSERT OR IGNORE INTO Race (nom_race, espece_id) VALUES
-- Races de chiens (espece_id = 1)
('Labrador', 1),
('Berger Allemand', 1),
('Golden Retriever', 1),
('Bulldog', 1),
-- Races de chats (espece_id = 2)
('Persan', 2),
('Siamois', 2),
('Maine Coon', 2),
('British Shorthair', 2),
-- Races de tortues (espece_id = 3)
('Tortue Hermann', 3),
('Tortue Grecque', 3),
-- Races de perroquets (espece_id = 4)
('Ara', 4),
('Cacatoès', 4);

-- Insertion de quelques propriétaires
INSERT OR IGNORE INTO Proprietaire (nom, prenom, adresse, telephone) VALUES
('Dupont', 'Marie', '12 rue des Fleurs, Paris', '0601020304'),
('Martin', 'Pierre', '5 avenue Victor Hugo, Lyon', '0612345678'),
('Bernard', 'Sophie', '8 boulevard de la Mer, Marseille', '0687654321'),
('Durand', 'Jean', '3 place de la République, Lille', '0698765432');

-- ==============================================
-- EXEMPLES DE REQUÊTES AVEC JOINTURES
-- ==============================================

-- 1. Lister toutes les tables
.tables

-- 2. Afficher le schéma de toutes les tables
.schema

-- 3. INNER JOIN : Afficher les races avec leur espèce
SELECT 
    Race.nom_race,
    Espece.nom_espece,
    Espece.description
FROM Race
INNER JOIN Espece ON Race.espece_id = Espece.id
ORDER BY Espece.nom_espece, Race.nom_race;

-- 4. Compter le nombre de races par espèce
SELECT 
    Espece.nom_espece,
    COUNT(Race.id) as nombre_races
FROM Espece
LEFT JOIN Race ON Espece.id = Race.espece_id
GROUP BY Espece.nom_espece
ORDER BY nombre_races DESC;

-- 5. Afficher les animaux avec leur espèce (depuis la table Animal existante)
SELECT 
    Animal.nom,
    Animal.espece,
    Animal.sexe,
    DATE(Animal.date_naissance) as date_naissance,
    Animal.commentaires
FROM Animal
WHERE Animal.nom IS NOT NULL
LIMIT 10;

-- 6. Statistiques par espèce
SELECT 
    espece,
    COUNT(*) as nombre_animaux,
    SUM(CASE WHEN sexe = 'M' THEN 1 ELSE 0 END) as males,
    SUM(CASE WHEN sexe = 'F' THEN 1 ELSE 0 END) as femelles,
    SUM(CASE WHEN nom IS NOT NULL THEN 1 ELSE 0 END) as avec_nom
FROM Animal
GROUP BY espece
ORDER BY nombre_animaux DESC;

-- 7. Animaux les plus vieux (calculer l'âge)
SELECT 
    nom,
    espece,
    DATE(date_naissance) as date_naissance,
    CAST((julianday('now') - julianday(date_naissance)) / 365.25 AS INTEGER) as age_annees
FROM Animal
WHERE nom IS NOT NULL
ORDER BY date_naissance ASC
LIMIT 10;
