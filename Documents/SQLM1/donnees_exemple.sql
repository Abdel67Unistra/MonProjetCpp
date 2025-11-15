-- ============================================
-- DONNÉES D'EXEMPLE - Système SAPHIR
-- ============================================

PRAGMA foreign_keys = ON;

-- ============================================
-- 1. SERVICES
-- ============================================

INSERT INTO Service (nom_service, description) VALUES
('Informatique', 'Service développement et infrastructure IT'),
('Ressources Humaines', 'Gestion du personnel et recrutement'),
('Commercial', 'Ventes et relation client'),
('Marketing', 'Communication et marketing digital'),
('Comptabilité', 'Gestion financière et comptable');

-- ============================================
-- 2. COMPÉTENCES
-- ============================================

INSERT INTO Competence (nom_competence, description, codification) VALUES
('Formation BAC+2', 'Niveau détudes minimum requis', 'BAC+2'),
('Formation BAC+5', 'Niveau Master ou équivalent', 'BAC+5'),
('Anglais', 'Maîtrise de la langue anglaise', 'A1-C2'),
('Python', 'Programmation en Python', 'Débutant-Expert'),
('SQL', 'Langage de requête bases de données', 'Débutant-Expert'),
('Gestion de projet', 'Méthodologies Agile/Scrum', 'Junior-Senior'),
('Communication', 'Compétences relationnelles', 'Basique-Avancé'),
('Excel', 'Maîtrise tableur Excel', 'Basique-Avancé'),
('Sécurité informatique', 'Cybersécurité', 'B1-B2'),
('JavaScript', 'Développement web frontend', 'Débutant-Expert');

-- ============================================
-- 3. TYPES DE POSTE
-- ============================================

INSERT INTO TypePoste (intitule, salaire_min, salaire_max) VALUES
('Technicien Junior', 25000.00, 32000.00),
('Technicien Senior', 32000.00, 42000.00),
('Ingénieur Junior', 35000.00, 45000.00),
('Ingénieur Senior', 45000.00, 60000.00),
('Chef de projet', 50000.00, 70000.00),
('Cadre dirigeant', 70000.00, 100000.00);

-- ============================================
-- 4. EMPLOYÉS/RECRUTEURS
-- ============================================

INSERT INTO Employe (nom, prenom, intitule_poste, service_id) VALUES
('Dubois', 'Marie', 'Responsable RH', 2),
('Lefebvre', 'Pierre', 'Chef de projet IT', 1),
('Martin', 'Sophie', 'Directrice Informatique', 1),
('Bernard', 'Jean', 'Responsable Commercial', 3),
('Petit', 'Claire', 'Responsable Marketing', 4);

-- Compétences que les employés peuvent juger
INSERT INTO EmployeCompetence (employe_id, competence_id) VALUES
-- Marie Dubois (RH) peut juger: Communication, Formation
(1, 1), (1, 2), (1, 7),
-- Pierre Lefebvre (Chef projet IT) : Python, SQL, Gestion projet
(2, 4), (2, 5), (2, 6),
-- Sophie Martin (Dir. IT) : toutes compétences IT
(3, 1), (3, 2), (3, 4), (3, 5), (3, 9), (3, 10),
-- Jean Bernard : Communication, Excel
(4, 7), (4, 8),
-- Claire Petit : Communication, Marketing
(5, 7);

-- ============================================
-- 5. POSTES À POURVOIR
-- ============================================

INSERT INTO Poste (numero_poste, intitule, descriptif, date_publication, salaire_propose, service_id, type_poste_id, est_ouvert, etape_en_cours) VALUES
('P2025-001', 'Développeur Python Junior', 
 'Développement dapplications backend en Python. Travail en équipe agile.', 
 '2025-01-15', 38000.00, 1, 3, 1, 1),

('P2025-002', 'Chef de projet IT', 
 'Gestion de projets informatiques complexes. Expérience en méthodologie Agile requise.', 
 '2025-02-01', 55000.00, 1, 5, 1, 1),

('P2025-003', 'Commercial Senior', 
 'Développement du portefeuille clients. Expérience en B2B exigée.', 
 '2025-02-10', 48000.00, 3, 4, 1, 1);

-- Compétences requises pour chaque poste
-- Poste P2025-001 (Développeur Python Junior)
INSERT INTO PosteCompetence (poste_id, competence_id, priorite, niveau_minimum) VALUES
(1, 1, 1, 'BAC+2'), -- Formation indispensable
(1, 4, 1, 'Intermédiaire'), -- Python indispensable
(1, 5, 2, 'Débutant'), -- SQL secondaire
(1, 3, 2, 'B2'); -- Anglais secondaire

-- Poste P2025-002 (Chef de projet IT)
INSERT INTO PosteCompetence (poste_id, competence_id, priorite, niveau_minimum) VALUES
(2, 2, 1, 'BAC+5'), -- Master indispensable
(2, 6, 1, 'Senior'), -- Gestion projet indispensable
(2, 4, 2, 'Intermédiaire'), -- Python secondaire
(2, 3, 2, 'B2'); -- Anglais secondaire

-- Poste P2025-003 (Commercial Senior)
INSERT INTO PosteCompetence (poste_id, competence_id, priorite, niveau_minimum) VALUES
(3, 1, 1, 'BAC+2'),
(3, 7, 1, 'Avancé'), -- Communication indispensable
(3, 8, 2, 'Avancé'); -- Excel secondaire

-- ============================================
-- 6. CANDIDATS
-- ============================================

INSERT INTO Candidat (nom, prenom, date_naissance, adresse, telephone, dernier_diplome, date_candidature) VALUES
('Dupont', 'Alice', '1998-05-12', '12 rue de Paris, Lyon', '0612345678', 'Licence Informatique', '2025-01-20'),
('Durant', 'Thomas', '1995-08-22', '5 avenue Victor Hugo, Paris', '0687654321', 'Master Informatique', '2025-01-18'),
('Moreau', 'Julie', '1997-03-15', '8 boulevard de la Mer, Marseille', '0698765432', 'DUT Informatique', '2025-01-25'),
('Lambert', 'Lucas', '1992-11-30', '3 place de la République, Lille', '0601020304', 'Master Management', '2025-02-05'),
('Rousseau', 'Emma', '1999-07-18', '15 rue du Commerce, Toulouse', '0623456789', 'Licence Commerce', '2025-02-12');

-- Compétences des candidats
-- Alice Dupont
INSERT INTO CandidatCompetence (candidat_id, competence_id, niveau) VALUES
(1, 1, 'BAC+3'), (1, 4, 'Intermédiaire'), (1, 5, 'Débutant'), (1, 3, 'B1');

-- Thomas Durant
INSERT INTO CandidatCompetence (candidat_id, competence_id, niveau) VALUES
(2, 2, 'BAC+5'), (2, 4, 'Avancé'), (2, 5, 'Avancé'), (2, 6, 'Intermédiaire'), (2, 3, 'B2');

-- Julie Moreau
INSERT INTO CandidatCompetence (candidat_id, competence_id, niveau) VALUES
(3, 1, 'BAC+2'), (3, 4, 'Débutant'), (3, 10, 'Intermédiaire');

-- Lucas Lambert
INSERT INTO CandidatCompetence (candidat_id, competence_id, niveau) VALUES
(4, 2, 'BAC+5'), (4, 6, 'Senior'), (4, 7, 'Avancé'), (4, 3, 'C1');

-- Emma Rousseau
INSERT INTO CandidatCompetence (candidat_id, competence_id, niveau) VALUES
(5, 1, 'BAC+3'), (5, 7, 'Avancé'), (5, 8, 'Avancé');

-- ============================================
-- 7. CANDIDATURES
-- ============================================

INSERT INTO Candidature (candidat_id, poste_id, date_candidature, est_spontanee, etape_atteinte, statut) VALUES
-- Pour le poste Développeur Python Junior (P2025-001)
(1, 1, '2025-01-20', 0, 1, 'poursuivre'), -- Alice
(2, 1, '2025-01-18', 0, 1, 'recruter'), -- Thomas
(3, 1, '2025-01-25', 0, 1, 'ne pas recruter'), -- Julie

-- Pour le poste Chef de projet IT (P2025-002)
(2, 2, '2025-02-05', 0, 1, 'poursuivre'), -- Thomas
(4, 2, '2025-02-05', 0, 1, 'recruter'), -- Lucas

-- Pour le poste Commercial Senior (P2025-003)
(5, 3, '2025-02-12', 0, 0, NULL); -- Emma (pas encore d'entretien)

-- ============================================
-- 8. ENTRETIENS
-- ============================================

-- Entretiens pour Alice Dupont (candidature_id = 1) - Étape 1
INSERT INTO Entretien (candidature_id, etape, date_entretien, duree_minutes, avis, justificatif) VALUES
(1, 1, '2025-01-25 09:00:00', 60, 'poursuivre', 'Bon profil, compétences Python à approfondir');

-- Entretiens pour Thomas Durant (candidature_id = 2) - Étape 1
INSERT INTO Entretien (candidature_id, etape, date_entretien, duree_minutes, avis, justificatif) VALUES
(2, 1, '2025-01-22 10:00:00', 60, 'recruter', 'Excellent candidat, très qualifié, expérience solide');

-- Entretiens pour Julie Moreau (candidature_id = 3) - Étape 1
INSERT INTO Entretien (candidature_id, etape, date_entretien, duree_minutes, avis, justificatif) VALUES
(3, 1, '2025-01-28 14:00:00', 45, 'ne pas recruter', 'Niveau Python insuffisant pour le poste');

-- Entretiens pour Thomas Durant sur poste Chef de projet (candidature_id = 4)
INSERT INTO Entretien (candidature_id, etape, date_entretien, duree_minutes, avis, justificatif) VALUES
(4, 1, '2025-02-08 11:00:00', 90, 'poursuivre', 'Compétences techniques excellentes, à évaluer sur gestion déquipe');

-- Entretiens pour Lucas Lambert (candidature_id = 5)
INSERT INTO Entretien (candidature_id, etape, date_entretien, duree_minutes, avis, justificatif) VALUES
(5, 1, '2025-02-08 15:00:00', 90, 'recruter', 'Profil idéal, grande expérience en gestion de projet');

-- Recruteurs ayant mené les entretiens
INSERT INTO EntretienRecruteur (entretien_id, employe_id) VALUES
-- Entretien 1 (Alice): Pierre Lefebvre
(1, 2),
-- Entretien 2 (Thomas pour dev): Sophie Martin et Pierre
(2, 2), (2, 3),
-- Entretien 3 (Julie): Pierre
(3, 2),
-- Entretien 4 (Thomas pour chef projet): Sophie Martin
(4, 3),
-- Entretien 5 (Lucas): Sophie et Marie
(5, 1), (5, 3);

-- ============================================
-- 9. OFFRES FAITES
-- ============================================

-- Offre faite à Thomas Durant pour le poste de développeur
INSERT INTO Offre (candidature_id, date_offre, salaire_offert, reponse, date_reponse) VALUES
(2, '2025-01-30', 40000.00, 'acceptée', '2025-02-02');

-- Mise à jour: Thomas a accepté le poste de développeur
UPDATE Poste SET est_pourvu = 1, candidat_recrute_id = 2, est_ouvert = 0 WHERE id = 1;
UPDATE Candidature SET est_clos = 1, classement = 1 WHERE id = 2;
