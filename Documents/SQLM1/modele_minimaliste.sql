-- ============================================
-- MODÉLISATION MINIMALISTE - Système SAPHIR
-- TD n°7 - Base de données de recrutement
-- ============================================

PRAGMA foreign_keys = ON;

-- ============================================
-- TABLES PRINCIPALES (6 tables essentielles)
-- ============================================

-- 1. SERVICE
CREATE TABLE Service (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(100) NOT NULL UNIQUE
);

-- 2. COMPETENCE
CREATE TABLE Competence (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(100) NOT NULL UNIQUE,
  codification VARCHAR(50) -- Ex: "BAC+2", "B2", etc.
);

-- 3. POSTE
CREATE TABLE Poste (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  numero VARCHAR(50) NOT NULL UNIQUE,
  intitule VARCHAR(200) NOT NULL,
  descriptif TEXT,
  date_publication DATE NOT NULL,
  salaire_min DECIMAL(10,2) NOT NULL,
  salaire_max DECIMAL(10,2) NOT NULL,
  salaire_propose DECIMAL(10,2),
  est_ouvert BOOLEAN DEFAULT 1,
  est_pourvu BOOLEAN DEFAULT 0,
  etape_en_cours INTEGER DEFAULT 1,
  service_id INTEGER NOT NULL,
  FOREIGN KEY (service_id) REFERENCES Service(id)
);

-- 4. CANDIDAT
CREATE TABLE Candidat (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(100) NOT NULL,
  prenom VARCHAR(100) NOT NULL,
  date_naissance DATE NOT NULL,
  adresse TEXT,
  telephone VARCHAR(20) NOT NULL,
  dernier_diplome VARCHAR(100)
);

-- 5. RECRUTEUR (Employé simplifié)
CREATE TABLE Recruteur (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  nom VARCHAR(100) NOT NULL,
  prenom VARCHAR(100) NOT NULL,
  intitule_poste VARCHAR(200),
  service_id INTEGER NOT NULL,
  FOREIGN KEY (service_id) REFERENCES Service(id)
);

-- 6. CANDIDATURE
CREATE TABLE Candidature (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  candidat_id INTEGER NOT NULL,
  poste_id INTEGER NOT NULL,
  date_candidature DATE NOT NULL DEFAULT CURRENT_DATE,
  etape_atteinte INTEGER DEFAULT 0,
  statut VARCHAR(50), -- "recruter", "ne pas recruter", "liste d'attente", "poursuivre", "re-convoquer"
  classement INTEGER,
  est_clos BOOLEAN DEFAULT 0,
  FOREIGN KEY (candidat_id) REFERENCES Candidat(id),
  FOREIGN KEY (poste_id) REFERENCES Poste(id),
  UNIQUE (candidat_id, poste_id)
);

-- ============================================
-- TABLES DE LIAISON (4 tables)
-- ============================================

-- 7. Compétences requises pour un POSTE
CREATE TABLE PosteCompetence (
  poste_id INTEGER NOT NULL,
  competence_id INTEGER NOT NULL,
  priorite INTEGER NOT NULL DEFAULT 1, -- 1=indispensable, 2+=secondaire
  niveau_min VARCHAR(50),
  PRIMARY KEY (poste_id, competence_id),
  FOREIGN KEY (poste_id) REFERENCES Poste(id),
  FOREIGN KEY (competence_id) REFERENCES Competence(id)
);

-- 8. Compétences d'un CANDIDAT
CREATE TABLE CandidatCompetence (
  candidat_id INTEGER NOT NULL,
  competence_id INTEGER NOT NULL,
  niveau VARCHAR(50),
  est_validee BOOLEAN, -- NULL=non évaluée, 1=validée, 0=invalidée
  PRIMARY KEY (candidat_id, competence_id),
  FOREIGN KEY (candidat_id) REFERENCES Candidat(id),
  FOREIGN KEY (competence_id) REFERENCES Competence(id)
);

-- 9. Compétences que le RECRUTEUR peut juger
CREATE TABLE RecruteurCompetence (
  recruteur_id INTEGER NOT NULL,
  competence_id INTEGER NOT NULL,
  PRIMARY KEY (recruteur_id, competence_id),
  FOREIGN KEY (recruteur_id) REFERENCES Recruteur(id),
  FOREIGN KEY (competence_id) REFERENCES Competence(id)
);

-- 10. ENTRETIEN
CREATE TABLE Entretien (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  candidature_id INTEGER NOT NULL,
  etape INTEGER NOT NULL,
  date_heure DATETIME NOT NULL,
  duree_minutes INTEGER DEFAULT 60,
  avis VARCHAR(50), -- "recruter", "ne pas recruter", "liste d'attente", "poursuivre", "re-convoquer"
  justificatif TEXT,
  FOREIGN KEY (candidature_id) REFERENCES Candidature(id)
);

-- 11. RECRUTEURS participant à un ENTRETIEN
CREATE TABLE EntretienRecruteur (
  entretien_id INTEGER NOT NULL,
  recruteur_id INTEGER NOT NULL,
  PRIMARY KEY (entretien_id, recruteur_id),
  FOREIGN KEY (entretien_id) REFERENCES Entretien(id),
  FOREIGN KEY (recruteur_id) REFERENCES Recruteur(id)
);

-- ============================================
-- INDEX pour performances
-- ============================================

CREATE INDEX idx_poste_ouvert ON Poste(est_ouvert);
CREATE INDEX idx_candidature_statut ON Candidature(statut);
CREATE INDEX idx_entretien_etape ON Entretien(etape);

-- ============================================
-- DONNÉES D'EXEMPLE MINIMALISTES
-- ============================================

-- Services
INSERT INTO Service (nom) VALUES ('Informatique'), ('RH'), ('Commercial');

-- Compétences
INSERT INTO Competence (nom, codification) VALUES 
('Python', 'Débutant-Expert'),
('Anglais', 'A1-C2'),
('BAC+2', 'Diplôme'),
('Gestion projet', 'Junior-Senior');

-- Poste
INSERT INTO Poste (numero, intitule, descriptif, date_publication, salaire_min, salaire_max, salaire_propose, service_id) 
VALUES ('P001', 'Développeur Python', 'Développement backend', '2025-01-15', 30000, 40000, 35000, 1);

-- Compétences du poste
INSERT INTO PosteCompetence (poste_id, competence_id, priorite, niveau_min) VALUES
(1, 1, 1, 'Intermédiaire'), -- Python indispensable
(1, 2, 2, 'B1'),            -- Anglais secondaire
(1, 3, 1, 'BAC+2');         -- Diplôme indispensable

-- Candidats
INSERT INTO Candidat (nom, prenom, date_naissance, telephone, dernier_diplome) VALUES
('Dupont', 'Alice', '1998-05-12', '0612345678', 'Licence Informatique'),
('Martin', 'Bob', '1995-08-22', '0687654321', 'Master Informatique');

-- Compétences des candidats
INSERT INTO CandidatCompetence (candidat_id, competence_id, niveau) VALUES
(1, 1, 'Intermédiaire'), (1, 2, 'B1'), (1, 3, 'BAC+3'),
(2, 1, 'Avancé'), (2, 2, 'B2'), (2, 3, 'BAC+5');

-- Candidatures
INSERT INTO Candidature (candidat_id, poste_id, etape_atteinte, statut) VALUES
(1, 1, 1, 'poursuivre'),
(2, 1, 1, 'recruter');

-- Recruteurs
INSERT INTO Recruteur (nom, prenom, intitule_poste, service_id) VALUES
('Dubois', 'Marie', 'Responsable RH', 2),
('Lefebvre', 'Pierre', 'Chef projet IT', 1);

-- Compétences des recruteurs
INSERT INTO RecruteurCompetence (recruteur_id, competence_id) VALUES
(1, 3), (1, 2), -- Marie peut juger diplôme et anglais
(2, 1), (2, 4); -- Pierre peut juger Python et gestion projet

-- Entretiens
INSERT INTO Entretien (candidature_id, etape, date_heure, duree_minutes, avis, justificatif) VALUES
(1, 1, '2025-01-25 09:00:00', 60, 'poursuivre', 'Bon profil à approfondir'),
(2, 1, '2025-01-25 10:00:00', 60, 'recruter', 'Excellent candidat');

-- Recruteurs des entretiens
INSERT INTO EntretienRecruteur (entretien_id, recruteur_id) VALUES
(1, 2), -- Pierre pour Alice
(2, 1), (2, 2); -- Marie et Pierre pour Bob
