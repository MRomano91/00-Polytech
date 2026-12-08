-- ###################################################################
-- # Application : PL/pgSQL script
-- # Fichier     : millesime.sql
-- # Auteur      : BERRIRI 
-- ###################################################################

-- ###################################################################
-- # Q1 : table miroir
-- ###################################################################

-- ***
-- *** création de vin_m, une table miroir de vin
-- ***  
DROP TABLE vin_m;
CREATE TABLE vin_m( 
   n_vin TEXT,
   /* ... */
   );  


-- ###################################################################
-- # Q2 : fonction
-- ###################################################################

-- ***
-- *** f_initialise_vin_m() 
-- *** --> Donner une description de la fonction
-- ***
CREATE OR REPLACE FUNCTION f_initialise_vin_m () RETURNS void AS $fun$
   DECLARE
      -- un curseur pour parcourir la table vin
      
      -- autres variables
      
   BEGIN
      RAISE NOTICE '*** Insertion dans vin_m ***';
      
      -- boucle sur le curseur
      FOR /* ... */ LOOP
      	 -- affectation des valeurs courantes (si besoin)
	 
	 -- création de la clé de vin_m
      	 
	 -- affichage du tuple inséré (ça ne peut pas faire de mal)
	    
      	 -- insertion du tuple dans vin_m
      END LOOP;
 
   EXCEPTION
      WHEN -- ...
   END;    
$fun$ LANGUAGE plpgsql;

-- ***
-- *** tests de la fonction f_initialise_vin_m()
-- ***
DELETE FROM vin_m;
SELECT f_initialise_vin_m();
SELECT f_initialise_vin_m(); -- pour tester l'exception


-- ###################################################################
-- # Q3 : déclencheur
-- ###################################################################

-- ***
-- *** f_calcule_millesime() 
-- *** --> Donner une description de la fonction
-- ***
CREATE OR REPLACE FUNCTION f_calcule_millesime () RETURNS TRIGGER AS
$fun$
   DECLARE
      -- ...
   BEGIN
      -- ...
   END;
$fun$ LANGUAGE plpgsql;

-- ***
-- *** d_calcule_millesime() 
-- *** --> Donner une description du trigger
-- ***
DROP TRIGGER d_calcule_millesime ON /* ... */;
CREATE TRIGGER d_calcule_millesime /* ... */
EXECUTE PROCEDURE f_calcule_millesime();

-- ***
-- tests du trigger d_calcule_millesime
-- ***
INSERT INTO vin_m
VALUES ('1988278', 'POMMARD', 1986, 'BOURGOGNE', 10);

INSERT INTO vin_m
VALUES ('1988278', 'POMMARD', NULL, 'BOURGOGNE', 10);

DELETE FROM vin_m;
SELECT f_initialise_vin_m();
