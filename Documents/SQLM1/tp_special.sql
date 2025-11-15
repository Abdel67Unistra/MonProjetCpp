-- ============================================
-- TD n°7 - Modélisation Base de Données
-- Système de gestion des recrutements - Société SAPHIR
-- ============================================

-- Activation des clés étrangères
PRAGMA foreign_keys = ON;

-- ============================================
-- 1. TABLES DE RÉFÉRENCE (NOMENCLATURES)
-- ============================================

-- Table des Services de l'entreprise
CREATE TABLE IF NOT EXISTS Service (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom_service VARCHAR(100) NOT NULL UNIQUE,
  description TEXT
);

-- Table des Compétences (nomenclature générale)
CREATE TABLE IF NOT EXISTS Competence (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom_competence VARCHAR(100) NOT NULL UNIQUE,
  description TEXT,
  codification VARCHAR(50) -- Ex: "BAC+2", "B2 anglais", "B1/B2 sécurité informatique"
);

-- Table des Types de Poste (lié à la grille salariale)
CREATE TABLE IF NOT EXISTS TypePoste (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  intitule VARCHAR(100) NOT NULL UNIQUE,
  salaire_min DECIMAL(10,2) NOT NULL,
  salaire_max DECIMAL(10,2) NOT NULL,
  CHECK (salaire_max >= salaire_min)
);

-- ============================================
-- 2. TABLES PRINCIPALES
-- ============================================

-- Table des Postes à pourvoir
CREATE TABLE IF NOT EXISTS Poste (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  numero_poste VARCHAR(50) NOT NULL UNIQUE,
  intitule VARCHAR(200) NOT NULL,
  descriptif TEXT,
  date_publication DATE NOT NULL,
  salaire_propose DECIMAL(10,2),
  est_ouvert BOOLEAN DEFAULT 1, -- 1 = ouvert, 0 = fermé
  est_pourvu BOOLEAN DEFAULT 0, -- 1 = pourvu, 0 = non pourvu
  etape_en_cours INTEGER DEFAULT 1,
  service_id INTEGER NOT NULL,
  type_poste_id INTEGER NOT NULL,
  candidat_recrute_id INTEGER, -- NULL si pas encore pourvu
  FOREIGN KEY (service_id) REFERENCES Service(id),
  FOREIGN KEY (type_poste_id) REFERENCES TypePoste(id),
  FOREIGN KEY (candidat_recrute_id) REFERENCES Candidat(id)
);

-- Table des Candidats
CREATE TABLE IF NOT EXISTS Candidat (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(100) NOT NULL,
  prenom VARCHAR(100) NOT NULL,
  date_naissance DATE NOT NULL,
  adresse TEXT,
  telephone VARCHAR(20) NOT NULL,
  dernier_diplome VARCHAR(100),
  date_candidature DATE NOT NULL DEFAULT CURRENT_DATE
);

-- Table des Employés/Recruteurs
CREATE TABLE IF NOT EXISTS Employe (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(100) NOT NULL,
  prenom VARCHAR(100) NOT NULL,
  intitule_poste VARCHAR(200),
  service_id INTEGER NOT NULL,
  FOREIGN KEY (service_id) REFERENCES Service(id)
);

-- ============================================
-- 3. TABLES DE LIAISON (RELATIONS N-N)
-- ============================================

-- Compétences requises pour un Poste (avec priorité et niveau)
CREATE TABLE IF NOT EXISTS PosteCompetence (
  poste_id INTEGER NOT NULL,
  competence_id INTEGER NOT NULL,
  priorite INTEGER NOT NULL DEFAULT 1, -- 1 = indispensable, 2+ = secondaire
  niveau_minimum VARCHAR(50), -- Ex: "BAC+2", "B2", etc.
  PRIMARY KEY (poste_id, competence_id),
  FOREIGN KEY (poste_id) REFERENCES Poste(id),
  FOREIGN KEY (competence_id) REFERENCES Competence(id),
  CHECK (priorite >= 1)
);

-- Compétences d'un Candidat (avec niveau)
CREATE TABLE IF NOT EXISTS CandidatCompetence (
  candidat_id INTEGER NOT NULL,
  competence_id INTEGER NOT NULL,
  niveau VARCHAR(50),
  est_validee BOOLEAN DEFAULT NULL, -- NULL = non évaluée, 1 = validée, 0 = invalidée
  PRIMARY KEY (candidat_id, competence_id),
  FOREIGN KEY (candidat_id) REFERENCES Candidat(id),
  FOREIGN KEY (competence_id) REFERENCES Competence(id)
);

-- Compétences que l'Employé peut juger
CREATE TABLE IF NOT EXISTS EmployeCompetence (
  employe_id INTEGER NOT NULL,
  competence_id INTEGER NOT NULL,
  PRIMARY KEY (employe_id, competence_id),
  FOREIGN KEY (employe_id) REFERENCES Employe(id),
  FOREIGN KEY (competence_id) REFERENCES Competence(id)
);

-- ============================================
-- 4. CANDIDATURES ET SUIVI
-- ============================================

-- Table des Candidatures (un candidat peut candidater à plusieurs postes)
CREATE TABLE IF NOT EXISTS Candidature (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  candidat_id INTEGER NOT NULL,
  poste_id INTEGER NOT NULL,
  date_candidature DATE NOT NULL DEFAULT CURRENT_DATE,
  est_spontanee BOOLEAN DEFAULT 0, -- 1 = spontanée, 0 = réponse à offre
  est_clos BOOLEAN DEFAULT 0, -- 1 = candidature close, 0 = en cours
  etape_atteinte INTEGER DEFAULT 0, -- Dernière étape atteinte
  statut VARCHAR(50), -- "recruter", "ne pas recruter", "liste d'attente", "poursuivre", "re-convoquer"
  classement INTEGER, -- Classement si statut = "recruter"
  FOREIGN KEY (candidat_id) REFERENCES Candidat(id),
  FOREIGN KEY (poste_id) REFERENCES Poste(id),
  UNIQUE (candidat_id, poste_id)
);

-- ============================================
-- 5. ENTRETIENS
-- ============================================

-- Table des Entretiens
CREATE TABLE IF NOT EXISTS Entretien (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  candidature_id INTEGER NOT NULL,
  etape INTEGER NOT NULL, -- Numéro de l'étape (1, 2, 3...)
  date_entretien DATETIME NOT NULL,
  duree_minutes INTEGER NOT NULL DEFAULT 60,
  avis VARCHAR(50), -- "recruter", "ne pas recruter", "liste d'attente", "poursuivre", "re-convoquer"
  justificatif TEXT,
  FOREIGN KEY (candidature_id) REFERENCES Candidature(id),
  CHECK (etape >= 1),
  CHECK (duree_minutes > 0)
);

-- Recruteurs participant à un Entretien (relation N-N)
CREATE TABLE IF NOT EXISTS EntretienRecruteur (
  entretien_id INTEGER NOT NULL,
  employe_id INTEGER NOT NULL,
  PRIMARY KEY (entretien_id, employe_id),
  FOREIGN KEY (entretien_id) REFERENCES Entretien(id),
  FOREIGN KEY (employe_id) REFERENCES Employe(id)
);

-- ============================================
-- 6. HISTORIQUE DES OFFRES
-- ============================================

-- Table des offres faites aux candidats
CREATE TABLE IF NOT EXISTS Offre (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  candidature_id INTEGER NOT NULL,
  date_offre DATE NOT NULL DEFAULT CURRENT_DATE,
  salaire_offert DECIMAL(10,2) NOT NULL,
  reponse VARCHAR(20), -- "acceptée", "refusée", "en attente"
  date_reponse DATE,
  FOREIGN KEY (candidature_id) REFERENCES Candidature(id)
);

-- ============================================
-- 7. INDEX POUR OPTIMISATION
-- ============================================

CREATE INDEX IF NOT EXISTS idx_poste_ouvert ON Poste(est_ouvert);
CREATE INDEX IF NOT EXISTS idx_candidature_statut ON Candidature(statut);
CREATE INDEX IF NOT EXISTS idx_candidature_clos ON Candidature(est_clos);
CREATE INDEX IF NOT EXISTS idx_entretien_etape ON Entretien(etape);
CREATE INDEX IF NOT EXISTS idx_candidat_date ON Candidat(date_candidature);

