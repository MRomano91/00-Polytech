-- ###################################################################
-- # Application : PL/pgSQL script
-- # Fichier     : stock.sql
-- # Auteur      : BERRIRI
-- ###################################################################

-- ###################################################################
-- # Q1 : modification de la table vin
-- ###################################################################

ALTER TABLE vin
DROP COLUMN stock ;

ALTER TABLE vin
ADD COLUMN stock INTEGER CHECK (stock >= 0);

-- ###################################################################
-- # Q2 et Q3 : fonctions pour initialiser les stocks
-- ###################################################################

-- ***
-- *** f_initialise_stock_vin(num_vin, qte)
-- *** --> Donner une description de la fonction
-- 
-- Parametres : 
--     num_vin (INTEGER) : numerot du vin dont on veut initialiser le stocke
--     qte (INTEGER) : Valeur initiale du stocke à implémenter
-- 
-- Verifie si qte est respect la condition imposée au champ stock de la table vin (valeur positive ou nul) 
-- puis mais à jour la valeur de stock
-- 
-- Returns :
--     Void
-- 
-- ***

CREATE OR REPLACE FUNCTION 
f_initialise_stock_vin(num_vin INTEGER, qte INTEGER) 
RETURNS void AS $fisv$
   BEGIN
	   IF qte < 0 THEN RAISE EXCEPTION 'QTE NEGATIVE : %', qte;
	   ELSE UPDATE vin SET stock = qte WHERE n_vin = num_vin ;
	   END IF ;
   END;
$fisv$ LANGUAGE plpgsql;

-- ***
-- *** tests de la fonction f_initialise_stock_vin()
-- ***

SELECT f_initialise_stock_vin(170, 12);

-- SELECT f_initialise_stock_vin(170, -666);

-- ***
-- *** f_initialise_stock()
-- *** --> Donner une description de la fonction
-- 
-- Parametres : none
-- 
-- initialise à 24 les stocks de tous les vins enregistres dans la table vin
-- 
-- Returns :
--     Void
-- 
-- ***

CREATE OR REPLACE FUNCTION f_initialise_stock() 
RETURNS void AS $fis$
   DECLARE 
      vins CURSOR FOR SELECT * FROM vin ;
      v_num vin.n_vin%TYPE;
   BEGIN
      FOR ligne IN vins LOOP
         v_num := ligne.n_vin ;
         perform f_initialise_stock_vin(v_num,24) ;
         RAISE NOTICE '%: stock à jour (24)' , v_num ;
   END LOOP;

   END;
$fis$ LANGUAGE plpgsql;

-- ***
-- *** tests de la fonction f_initialise_stock_vin()
-- ***

SELECT f_initialise_stock();

-- ###################################################################
-- # Q4 et Q5 : triggers 
-- ###################################################################

-- ***
-- *** f_verifie_stock() 
-- *** --> Donner une description de la fonction
-- 
-- Parametres : none
-- 
-- Vérifie si les stocks du vin commandes sont suffisants.
-- 
-- Returns :
--     NEW : la ligne du tableau commande etudiant etudiée
-- 
-- ***

CREATE OR REPLACE FUNCTION f_verifie_stock()
RETURNS TRIGGER AS $fvs$
DECLARE
   stock_dispo vin.stock%TYPE;
BEGIN
   SELECT stock INTO stock_dispo
   FROM vin
   WHERE n_vin = NEW.n_vin;

   IF stock_dispo IS NULL THEN
      RAISE EXCEPTION 'Vin inexistant : %', NEW.n_vin;
   END IF;

   IF NEW.c_qte > stock_dispo THEN
      RAISE EXCEPTION 'Stock insuffisant pour le vin n°% : demandé %, disponible %', NEW.n_vin, NEW.c_qte, stock_dispo;
   END IF;

   RETURN NEW;
END;
$fvs$ LANGUAGE plpgsql;

-- ***
-- *** d_verifie_stock() 
-- *** --> Donner une description du trigger
-- *** lance la fonction vérification des stocks du vin avant les commandes : d_verifie_stock
-- ***

DROP TRIGGER IF EXISTS d_verifie_stock ON commande;
CREATE TRIGGER d_verifie_stock
BEFORE INSERT OR UPDATE ON commande
FOR EACH ROW
EXECUTE FUNCTION f_verifie_stock();

-- ***
-- tests du trigger d_verifie_stock
-- ***
-- INSERT INTO commande

-- ***
-- *** f_diminue_stock()
-- *** --> Donner une description de la fonction
-- 
-- Parametres : none
-- 
-- Modifie automatiquement le stock de la table vin apres un insert ans la table commande 
-- 
-- Returns :
--     NEW : ligne du tableau commande
-- 
-- ***
CREATE OR REPLACE FUNCTION f_diminue_stock() 
RETURNS TRIGGER AS $fds$
BEGIN
    UPDATE vin
    SET stock = stock - NEW.c_qte
    WHERE n_vin = NEW.n_vin;

    RETURN NEW;
END;
$fds$ LANGUAGE plpgsql;

-- ***
-- *** d_verifie_stock()
-- *** --> Donner une description du déclencheur
-- lance f_diminue_stock quand un INSERT est effectue sur commande
-- ***

DROP TRIGGER IF EXISTS d_diminue_stock ON commande;

CREATE TRIGGER d_diminue_stock
AFTER INSERT ON commande
FOR EACH ROW
EXECUTE FUNCTION f_diminue_stock();

-- ***
-- tests du trigger d_diminue_stock
-- ***

SELECT n_vin, stock FROM vin WHERE n_vin = 170;
DELETE FROM commande WHERE n_commande = 15; 
INSERT INTO commande VALUES (15, 1400, 170, current_date, 6);

SELECT * FROM vin