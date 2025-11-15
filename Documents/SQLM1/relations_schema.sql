-- ============================================
-- VISUALISER LES RELATIONS ENTRE LES TABLES
-- ============================================

-- Activer les clés étrangères (important !)
PRAGMA foreign_keys = ON;

-- 1. Afficher tout le schéma de la base de données
.schema

-- 2. Voir les clés étrangères d'une table spécifique
-- Format: id|seq|table|from|to|on_update|on_delete|match
PRAGMA foreign_key_list(Race);
PRAGMA foreign_key_list(Animal);
PRAGMA foreign_key_list(Proprietaire);

-- 3. Voir les informations détaillées sur les colonnes
PRAGMA table_info(Animal);
PRAGMA table_info(Espece);
PRAGMA table_info(Race);
PRAGMA table_info(Proprietaire);

-- 4. Lister toutes les tables avec leurs relations
SELECT 
    name as "Nom de la table",
    type as "Type",
    sql as "Definition SQL"
FROM sqlite_master 
WHERE type = 'table' 
  AND name NOT LIKE 'sqlite_%'
ORDER BY name;

-- ============================================
-- SCHÉMA ACTUEL DES RELATIONS
-- ============================================

/*
DIAGRAMME DES RELATIONS:

┌─────────────┐
│   Espece    │ (Table principale)
├─────────────┤
│ id (PK)     │◄─┐
│ nom_espece  │  │
│ description │  │
└─────────────┘  │
                 │ FOREIGN KEY
                 │
┌─────────────┐  │
│    Race     │  │
├─────────────┤  │
│ id (PK)     │  │
│ nom_race    │  │
│ espece_id   │──┘ (FK → Espece.id)
└─────────────┘

┌──────────────┐
│ Proprietaire │ (Table indépendante)
├──────────────┤
│ id (PK)      │
│ nom          │
│ prenom       │
│ adresse      │
│ telephone    │
└──────────────┘

┌──────────────┐
│   Animal     │ (Table indépendante pour le moment)
├──────────────┤
│ id (PK)      │
│ espece       │ (texte, pas de FK pour le moment)
│ sexe         │
│ date_naiss.  │
│ nom          │
│ commentaires │
└──────────────┘

LÉGENDE:
PK = Primary Key (Clé Primaire)
FK = Foreign Key (Clé Étrangère)
*/

-- ============================================
-- EXEMPLES DE JOINTURES AVEC CES RELATIONS
-- ============================================

-- JOINTURE Race → Espece (via espece_id)
SELECT 
    Race.id as "ID Race",
    Race.nom_race as "Nom de la race",
    Race.espece_id as "ID Espèce",
    Espece.nom_espece as "Nom de l'espèce"
FROM Race
INNER JOIN Espece ON Race.espece_id = Espece.id
ORDER BY Espece.nom_espece, Race.nom_race;

-- Compter les races par espèce (avec LEFT JOIN)
SELECT 
    Espece.id,
    Espece.nom_espece as "Espèce",
    COUNT(Race.id) as "Nombre de races"
FROM Espece
LEFT JOIN Race ON Espece.id = Race.espece_id
GROUP BY Espece.id, Espece.nom_espece
ORDER BY "Nombre de races" DESC;

-- ============================================
-- VÉRIFIER L'INTÉGRITÉ RÉFÉRENTIELLE
-- ============================================

-- Vérifier si toutes les clés étrangères sont valides
PRAGMA foreign_key_check;

-- Si vous voulez vérifier une table spécifique
PRAGMA foreign_key_check(Race);

-- ============================================
-- CRÉER UNE NOUVELLE TABLE AVEC RELATION
-- ============================================

-- Exemple: Lier Animal à Espece et Proprietaire
/*
CREATE TABLE IF NOT EXISTS Animal_v2 (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(30),
  sexe CHAR(1),
  date_naissance DATETIME NOT NULL,
  commentaires TEXT,
  espece_id INTEGER NOT NULL,
  race_id INTEGER,
  proprietaire_id INTEGER,
  FOREIGN KEY (espece_id) REFERENCES Espece(id),
  FOREIGN KEY (race_id) REFERENCES Race(id),
  FOREIGN KEY (proprietaire_id) REFERENCES Proprietaire(id)
);
*/
