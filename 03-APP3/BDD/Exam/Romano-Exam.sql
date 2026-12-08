
----------------------------------- PARTIE 1 -----------------------------------

-- 1.1
SELECT maladie, symptome_1, symptome_2
FROM t_Diagnostic_details
WHERE symptome_1 = 'Cephalees' 
OR symptome_2 = 'Cephalees'

-- 1.2
select * 
FROM t_Personne
WHERE nom LIKE 'H%';

-- 1.3 a)
SELECT libelle as Specialite , s.code_specialite , maladie
FROM t_Specialite s JOIN t_Diagnostic_details dd
ON s.code_specialite = dd.code_specialite;

-- 1.3 b)
SELECT libelle as Specialite s.code_specialite , maladie
FROM t_Specialite s , t_Diagnostic_details dd
WHERE s.code_specialite = dd.code_specialite;

-- 1.4 a)
CREATE VIEW v_Medecin 
AS
SELECT * 
FROM t_Medecin;


-- 1.4 b) 
CREATE VIEW v_Patient
AS
SELECT *
FROM t_Personne pe JOIN t_Patient pa 
ON pe.code_personne = pa.code_patient;

-- 1.5 a)
SELECT DISTINCT nom , prenom , maladie , dd.code_specialite
FROM v_Patient p JOIN t_Diagnostic d ON  p.code_patient = d.code_patient
JOIN t_Diagnostic_details dd ON d.diagnostic = dd.code_diagnostic 
WHERE dd.code_specialite = 13;

-- 1.5 b)
SELECT DISTINCT nom , prenom , maladie , dd.code_specialite
FROM v_Patient p , t_Diagnostic d , t_Diagnostic_details dd
WHERE p.code_patient = d.code_patient
AND d.diagnostic = dd.code_diagnostic 
AND dd.code_specialite = 13;

-- 1.6 a)
SELECT DISTINCT nom , maladie
FROM v_Patient p JOIN t_Diagnostic d ON  p.code_patient = d.code_patient
JOIN t_Diagnostic_details dd ON d.diagnostic = dd.code_diagnostic 
JOIN t_Specialite s ON dd.code_specialite = s.code_specialite
WHERE s.libelle = 'Maladies genetiques';

-- 1.6 b)

SELECT DISTINCT nom, maladie
FROM v_Patient p , t_Diagnostic d , t_Diagnostic_details dd  , t_Specialite s
WHERE p.code_patient = d.code_patient
AND d.diagnostic = dd.code_diagnostic 
AND dd.code_specialite = s.code_specialite
AND s.libelle = 'Maladies genetiques';

-- 1.7 a)
SELECT DISTINCT s1.libelle as l1 , s2.libelle as l2
FROM v_Medecin m , t_Specialite s1 , t_Specialite s2
WHERE m.specialite_1 = s1.code_specialite 
AND m.specialite_2 = s2.code_specialite
AND (s1.libelle like 'M%' OR s2.libelle like 'M%');

-- 1.7 b)
SELECT DISTINCT s1.libelle as l1 , s2.libelle as l2
FROM v_Medecin m JOIN t_Specialite s1 ON m.specialite_1 = s1.code_specialite 
JOIN t_Specialite s2 ON m.specialite_2 = s2.code_specialite
WHERE (s1.libelle like 'M%' OR s2.libelle like 'M%')

-- 1.8 
SELECT DISTINCT m.code_medecin , s1_1.libelle , s1_2.libelle , s2.libelle
FROM t_Specialite s1_1 JOIN v_Medecin m ON m.specialite_1 = s1_1.code_specialite 
JOIN t_Specialite s1_2 ON m.specialite_2 = s1_2.code_specialite
JOIN t_Diagnostic d ON m.code_medecin = d.code_medecin
JOIN t_Diagnostic_details dd ON dd.code_diagnostic = d.diagnostic
JOIN t_Specialite s2 ON dd.code_specialite = s2.code_specialite
WHERE s2.libelle = 'Maladies infectieuses'
AND (s1_1.libelle = 'Maladies infectieuses' OR s1_2.libelle = 'Maladies infectieuses');

-- 1.9
SELECT DISTINCT m.code_medecin , COUNT(d.diagnostic) as nb
FROM v_Medecin m JOIN t_Diagnostic d ON m.code_medecin = d.code_medecin
GROUP BY m.code_medecin
ORDER BY COUNT(d.diagnostic) DESC 

-- 1.10
SELECT DISTINCT s.code_specialite , COUNT(dd.code_diagnostic) as nb_diagnostic
FROM t_Diagnostic_details dd JOIN t_Specialite s ON s.code_specialite = dd.code_specialite
GROUP BY s.code_specialite
HAVING COUNT(dd.code_diagnostic) >= 2 ;

-- 1.11
SELECT DISTINCT code_personne, nom, prenom
FROM v_Medecin m JOIN t_Personne p ON m.code_medecin = p.code_personne
EXCEPT
(
	SELECT DISTINCT code_personne, nom, prenom
	FROM v_Medecin m JOIN t_Personne p ON m.code_medecin = p.code_personne
	JOIN t_Diagnostic d ON m.code_medecin = d.code_medecin
);

-- 1.12
SELECT DISTINCT code_personne, nom, prenom
FROM v_Medecin m JOIN t_Personne p ON m.code_medecin = p.code_personne
WHERE m.specialite_1 NOT IN
(
	SELECT DISTINCT dd.code_specialite
	FROM v_Medecin m JOIN t_Diagnostic d ON m.code_medecin = d.code_medecin
	JOIN t_Diagnostic_details dd ON dd.code_diagnostic = d.diagnostic
)
ORDER BY code_personne

----------------------------------- PARTIE 2 -----------------------------------


-- 2.1
ALTER TABLE  t_Medecin 
ADD constraint n_cas_positiv 
CHECK (t_Medecin.nb_cas >= 0);

-- 2.2
UPDATE t_Medecin
SET nb_cas = 26
WHERE code_medecin = 1;

-- 2.3
CREATE OR REPLACE FUNCTION f_initialise_medecin_cas ( param_code_medecin INTEGER , param_nb_cas BIGINT )
RETURNS VOID
AS $fun$
	BEGIN
		UPDATE t_Medecin
		SET nb_cas = param_nb_cas
		WHERE code_medecin = param_code_medecin;
	END ;
$fun$ LANGUAGE plpgsql ;

-- 2.4
CREATE OR REPLACE FUNCTION f_initialise_nb_cas_0() 
RETURNS void AS $finc$
   DECLARE 
      medecins CURSOR FOR SELECT * FROM t_Medecin ;
      code t_Medecin.code_medecin%TYPE;
   BEGIN
      FOR ligne IN medecins LOOP
         code := ligne.code_medecin ;
         perform f_initialise_medecin_cas(code,0) ;
         RAISE NOTICE '%: nb_cas à jour (0)' , code ;
   END LOOP;

   END;
$finc$ LANGUAGE plpgsql;

-- 2.5

CREATE OR REPLACE FUNCTION f_initialise_nb_cas() 
RETURNS void AS $finc$
   DECLARE 
   	  ligne RECORD ;
      code t_Medecin.code_medecin%TYPE;
	  nb_cas INT;
   BEGIN
      FOR ligne IN (
		SELECT DISTINCT m.code_medecin , COUNT(d.diagnostic) as nb
		FROM v_Medecin m JOIN t_Diagnostic d ON m.code_medecin = d.code_medecin
		GROUP BY m.code_medecin
		ORDER BY COUNT(d.diagnostic) DESC 
	  ) LOOP
         code := ligne.code_medecin ;
		 nb_cas := ligne.nb ;
         perform f_initialise_medecin_cas(code,nb_cas) ;
         RAISE NOTICE '%: nb_cas à jour (%)' , code , nb_cas;
   END LOOP;

   END;
$finc$ LANGUAGE plpgsql;

-- 2.6

CREATE OR REPLACE FUNCTION f_maj_nb_cas () RETURNS TRIGGER AS
$fmajnbc$
	BEGIN
		perform f_initialise_nb_cas() ;
	END ;
$fmajnbc$ LANGUAGE plpgsql ;

CREATE TRIGGER d_maj_nb_cas
BEFORE UPDATE OR INSERT OR DELETE ON t_Diagnostic
FOR EACH ROW
EXECUTE PROCEDURE f_maj_nb_cas();


SELECT f_initialise_medecin_cas (3 , 4) ;
INSERT INTO t_Diagnostic VALUES (34 , 3, 'D26 ');
SELECT * FROM t_Medecin WHERE code_medecin = 3;
DELETE FROM t_Diagnostic WHERE diagnostic = 'D26 ' AND code_medecin = 3;
SELECT * FROM t_Medecin WHERE code_medecin = 3;


----------------------------------- PARTIE 2 -----------------------------------


-- 3.1

drop schema if exists produits cascade ;
create schema produits ;
set search_path to produits ;

-- CRÉATION DES TABLES : 
-- If tables exist already
DROP TABLE Producteur;
DROP TABLE Consommateur;
DROP TABLE Produit;

CREATE TABLE Producteur (
    raison_sociale VARCHAR(50),
    region VARCHAR(25),
    CONSTRAINT pk_producteur PRIMARY KEY(raison_sociale),
    CONSTRAINT region_values CHECK (region in ('Provence - Alpes Cote d Azur', 'Languedoc - Roussillon', 'Rhone - Alpes'))
);

CREATE TABLE Consommateur (
    _login VARCHAR(8),
    email VARCHAR(100),
    nom VARCHAR(50) NOT NULL,
    prenom VARCHAR(50) NOT NULL,
    code_postal INT NOT NULL,
    CONSTRAINT pk_consommateur PRIMARY KEY(_login,email),
    CONSTRAINT cle_consommateur UNIQUE (nom,prenom,code_postal),
    CONSTRAINT code_postal_values CHECK (code_postal between (1000 ,99999))
);

CREATE TABLE Produit (
    id_produit INT,
    _description VARCHAR(250),
    produit_par VARCHAR(50) NOT NULL,
	consomme_par_login VARCHAR(8),
	consomme_par_email VARCHAR(100),
    CONSTRAINT pk_produit PRIMARY KEY(id_produit),
    CONSTRAINT fk_producteur 
        FOREIGN KEY (produit_par) 
        REFERENCES Producteur(raison_sociale),
    CONSTRAINT fk_consommateur 
        FOREIGN KEY (consomme_par_login,consomme_par_email) 
        REFERENCES Consommateur(_login,email)
);

-- 3.2
-- DROP sur les contraintes, DELETE sur le producteur
ALTER TABLE Produit
DROP CONSTRAINT fk_producteur ;

DELETE FROM Producteur
WHERE raison_sociale = num_choisi ;

-- 3.3
-- Utiliser le mot cle CASCADE dans l'instruction DELETE
DELETE CASCADE FROM Producteur
WHERE raison_sociale = num_choisi ;
