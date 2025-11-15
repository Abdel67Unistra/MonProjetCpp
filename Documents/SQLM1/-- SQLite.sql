-- SQLite

--
-- Table structure for table `Animal`
--

CREATE TABLE IF NOT EXISTS Animal (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  espece VARCHAR(40) NOT NULL,
  sexe CHAR(1) DEFAULT NULL,
  date_naissance DATETIME NOT NULL,
  nom VARCHAR(30) DEFAULT NULL,
  commentaires TEXT
);

--
-- Dumping data for table Animal
--

INSERT INTO Animal (id, espece, sexe, date_naissance, nom, commentaires) VALUES
(1, 'chien ', 'M', '2010-04-05 13:43:00', 'Rox', 'Mordille\r\nbeaucoup'),
(2, 'chat', NULL, '2010-03-24 02:23:00', 'Roucky', NULL),
(3, 'tortue', 'F', '2009-08-03 05:12:00', NULL, NULL),
(4, 'chat', NULL, '2010-10-03 16:44:00', 'Choupi', NULL),
(5, 'tortue', 'F', '2009-06-13 08:17:00', 'Bobosse', 'Carapace bizarre'),
(6, 'chien', 'M', '2008-12-06 05:18:00', 'Carolin', NULL),
(7, 'chat', 'M', '2008-09-11 15:38:00', 'Bagherra', NULL),
(8, 'tortue', NULL, '2010-08-23 05:18:00', NULL, NULL),
(9, 'chienne', 'F', '2008-12-06 05:18:00', 'Carolinne', NULL),
(10, 'chat', 'M', '2008-09-11 15:38:00', NULL, NULL),
(11, 'tortue', NULL, '2010-08-23 05:18:00', NULL, NULL),
(12, 'chat', 'M', '2009-05-14 06:42:00', 'Boucan', NULL),
(13, 'chat', 'F', '2006-05-19 16:06:00', 'Callune', NULL),
(14, 'chat', 'F', '2009-05-14 06:45:00', 'Boule', NULL),
(15, 'chat', 'F', '2008-04-20 03:26:00', 'Zara', NULL),
(16, 'chat', 'F', '2007-03-12 12:00:00', 'Milla', NULL),
(17, 'chat', 'F', '2006-05-19 15:59:00', 'Feta', NULL),
(18, 'chat', 'F', '2008-04-20 03:20:00', 'Bilba', 'Sourde de l''oreille droite à 80%'),
(19, 'chat', 'F', '2007-03-12 11:54:00', 'Cracotte', NULL),
(20, 'chat', 'F', '2006-05-19 16:16:00', 'Cawette', NULL),
(21, 'tortue', 'F', '2007-04-01 18:17:00', 'Nikki', NULL),
(22, 'tortue', 'F', '2009-03-24 08:23:00', 'Tortilla', NULL),
(23, 'tortue', 'F', '2009-03-26 01:24:00', 'Scroupy', NULL),
(24, 'tortue', 'F', '2006-03-15 14:56:00', 'Lulla', NULL),
(25, 'tortue', 'F', '2008-03-15 12:02:00', 'Dana', NULL),
(26, 'tortue', 'F', '2009-05-25 19:57:00', 'Cheli', NULL),
(27, 'tortue', 'F', '2007-04-01 03:54:00', 'Chicaca', NULL),
(28, 'tortue', 'F', '2006-03-15 14:26:00', 'Redbul', 'Insomniaque'),
(29, 'tortue', 'M', '2007-04-02 01:45:00', 'Spoutnik', NULL),
(30, 'tortue', 'M', '2008-03-16 08:20:00', 'Bubulle', NULL),
(31, 'tortue', 'M', '2008-03-15 18:45:00', 'Relou', 'Surpoids'),
(32, 'tortue', 'M', '2009-05-25 18:54:00', 'Bulbizard', NULL),
(33, 'perroquet', 'M', '2007-03-04 19:36:00', 'Safran', NULL),
(34, 'perroquet', 'M', '2008-02-20 02:50:00', 'Gingko', NULL),
(35, 'perroquet', 'M', '2009-03-26 08:28:00', 'Bavard', NULL),
(36, 'perroquet', 'F', '2009-03-26 07:55:00', 'Parlotte', NULL),
(37, 'chien', 'F', '2008-02-20 15:45:00', 'Canaille', NULL),
(38, 'chien', 'F', '2009-05-26 08:54:00', 'Cali', NULL),
(39, 'chien', 'F', '2007-04-24 12:54:00', 'Rouquine', NULL),
(40, 'chien', 'F', '2009-05-26 08:56:00', 'Fila', NULL),
(41, 'chien', 'F', '2008-02-20 15:47:00', 'Anya', NULL),
(42, 'chien', 'F', '2009-05-26 08:50:00', 'Louya', NULL),
(43, 'chien', 'F', '2008-03-10 13:45:00', 'Welva', NULL),
(44, 'chien', 'F', '2007-04-24 12:59:00', 'Zira', NULL),
(45, 'chien', 'F', '2009-05-26 09:02:00', 'Java', NULL),
(46, 'chien', 'M', '2007-04-24 12:45:00', 'Balou', NULL),
(47, 'chien', 'M', '2008-03-10 13:43:00', 'Pataud', NULL),
(48, 'chien', 'M', '2007-04-24 12:42:00', 'Bouli', NULL),
(49, 'chien', 'M', '2009-03-05 13:54:00', 'Zoulou', NULL),
(50, 'chien', 'M', '2007-04-12 05:23:00', 'Cartouche', NULL),
(51, 'chien', 'M', '2006-05-14 15:50:00', 'Zambo', NULL),
(52, 'chien', 'M', '2006-05-14 15:48:00', 'Samba', NULL),
(53, 'chien', 'M', '2008-03-10 13:40:00', 'Moka', NULL),
(54, 'chien', 'M', '2006-05-14 15:40:00', 'Pilou', NULL),
(55, 'chat', 'M', '2009-05-14 06:30:00', 'Fiero', NULL),
(56, 'chat', 'M', '2007-03-12 12:05:00', 'Zonko', NULL),
(57, 'chat', 'M', '2008-02-20 15:45:00', 'Filou', NULL),
(58, 'chat', 'M', '2007-03-12 12:07:00', 'Farceur', NULL),
(59, 'chat', 'M', '2006-05-19 16:17:00', 'Caribou', NULL),
(60, 'chat', 'M', '2008-04-20 03:22:00', 'Capou', NULL),
(61, 'chat', 'M', '2006-05-19 16:56:00', 'Raccou', 'Pas de queue depuis la naissance');

--
-- Afficher toutes les données de la table Animal
--
SELECT * FROM Animal;