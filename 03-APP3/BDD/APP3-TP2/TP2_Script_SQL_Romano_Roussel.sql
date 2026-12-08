-- ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤ PREAMBULE ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤

---------------------------- CRÉATION DU SCHÉMA VINS : ----------------------------

drop schema if exists vins cascade ;
create schema vins ;
set search_path to vins ;

---------------------------- CRÉATION DES TABLES : ----------------------------
-- If tables exist already
DROP TABLE livraison;
DROP TABLE commande;
DROP TABLE buveur;
DROP TABLE vin;
DROP TABLE viticulteur;

CREATE TABLE viticulteur(
n_viticulteur INTEGER,
nom VARCHAR(30),
prenom VARCHAR(20),
ville VARCHAR(30),
CONSTRAINT pk_viticulteur PRIMARY KEY(n_viticulteur));

CREATE TABLE vin( 
n_vin INTEGER,
cru VARCHAR(20) CONSTRAINT nn_cru NOT NULL,
millesime INTEGER CONSTRAINT nn_millesime NOT NULL,
region VARCHAR(15),
n_viticulteur INTEGER CONSTRAINT fk_nn_n_viticulteur NOT NULL,
CONSTRAINT pk_vin PRIMARY KEY(n_vin),
CONSTRAINT ck_vin UNIQUE(cru, millesime, n_viticulteur),
CONSTRAINT fk_viticulteur FOREIGN KEY (n_viticulteur) REFERENCES 
viticulteur(n_viticulteur), 
CONSTRAINT dom_millesime CHECK(millesime > 1970 AND millesime <
2012)); 

CREATE TABLE buveur( 
n_buveur INTEGER,
nom VARCHAR(20),
prenom VARCHAR(20),
ville VARCHAR(30),
CONSTRAINT pk_buveur PRIMARY KEY (n_buveur));

CREATE TABLE commande( 
n_commande INTEGER,
n_buveur INTEGER CONSTRAINT fk_nn_buveur NOT NULL,
n_vin INTEGER CONSTRAINT fk_nn_vin NOT NULL,
c_date DATE  CONSTRAINT nn_c_date NOT NULL,
c_qte INTEGER ,
CONSTRAINT pk_commande PRIMARY KEY (n_commande),
CONSTRAINT ck_commande UNIQUE (n_buveur, n_vin, c_date),
CONSTRAINT fk_buveur FOREIGN KEY(n_buveur) REFERENCES
buveur(n_buveur), 
CONSTRAINT fk_vin FOREIGN KEY(n_vin) REFERENCES vin(n_vin), 
CONSTRAINT dom_c_qte CHECK(c_qte =6 OR c_qte = 12 OR c_qte = 18)); 

CREATE TABLE livraison( 
n_commande INTEGER,
l_date DATE,
l_qte INTEGER CONSTRAINT nn_l_qte NOT NULL,
CONSTRAINT pk_livraison PRIMARY KEY(n_commande, l_date),
CONSTRAINT fk_commande FOREIGN KEY (n_commande) REFERENCES
commande(n_commande)); 

-- ALTER TABLE buveur RENAME ville TO b_ville;
-- ALTER TABLE viticulteur RENAME ville TO v_ville;

---------------------------- ALIMENTATION DES TABLES : ----------------------------

-- Commandes d'import depuis les fichiers CSV
/*
COPY viticulteur 
FROM '/path/to/fill_viticulteurs.csv'
DELIMITER ','
csv;

COPY buveur
FROM '/path/to/fill_buveurs.csv'
DELIMITER ','
csv;

COPY vin
FROM '/path/to/fill_vins.csv'
DELIMITER ','
csv;
*/

-- Insertion des commandes
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (8, 1400, 140, 12, '2002-01-10'); 
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (3, 1500, 188, 12, '2001-09-10'); 
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (2, 1500, 100, 18, '2000-11-20');
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (5, 1300, 140, 6, '2000-03-18');
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (4, 1600, 175, 6, '2000-02-12'); 
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (1, 1600, 190, 6, '2001-06-30'); 
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (6, 1100, 140, 12, '2002-12-24'); 
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (7, 1200, 188, 12, '2002-12-24'); 
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (11, 1200, 140, 12, '2002-12-12'); 
INSERT INTO commande(n_commande, n_buveur, n_vin, c_qte, c_date)
VALUES (12, 1100, 120, 6, '2001-12-13'); 

-- Insertion des livraisons
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (2, 12, '2000-11-30');
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (1, 6, '2001-07-20');
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (2, 6, '2000-12-20');
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (3, 12, '2001-10-23');
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (4, 6, '2001-01-11');
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (6, 6, '2003-01-15');
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (7, 6, '2002-12-28');
INSERT INTO livraison (n_commande, l_qte, l_date) 
VALUES (7, 6, '2003-01-05');

-- ========================== PARTIE 1 : Projections et restrictions ==========================

-- 1. Liste des noms des buveurs
select prenom, nom
from vins.buveur b;

-- 2. Liste des différentes villes où habitent les viticulteurs triée par ordre alphabétique décroissant
select distinct ville
from vins.viticulteur v 
order by  v.ville desc;

-- 3. Liste des numéros de commande et de la quantité associée pour les commandes dont la quantité est comprise entre 6 et 15 (bornes comprises)
select n_commande, c_qte
from vins.commande c 
where c.c_qte >= 6 and c.c_qte <= 15;

-- 4. Liste des commandes livrées après le 25/12/2002
select distinct n_commande 
from vins.livraison l 
where l.l_date > '2002-12-25'::date;

-- 5. Numéros, crus et régions des vins dont la région commence par ’BO’ ou se termine par ’NE’
select n_vin, cru, region
from vins.vin v 
where v.region like 'BO%' or v.region like '%NE';

-- ========================== PARTIE 2 : Projections et restrictions ==========================
-- Questions Préalables

SELECT *
FROM vin NATURAL JOIN viticulteur ;

-- 1 : viticulteurs qui proposentdes vins de ’LOIRE’ de millesime 1993
SELECT DISTINCT vin.n_viticulteur n , nom
FROM viticulteur vit JOIN vin v ON v.n_viticulteur = vit.n_viticulteur
WHERE vin.millesime = 1993  AND vin.region= 'LOIRE' ;
-- 1 bis
SELECT DISTINCT vin.n_viticulteur n , nom
FROM viticulteur vit , vin v 
WHERE v.n_viticulteur = vit.n_viticulteur
AND vin.millesime = 1993  AND vin.region= 'LOIRE' ;

-- 2 : buveurs ayant command ́e un vin de cru ’POMMARD’
SELECT DISTINCT c.n_buveur n , b.nom
FROM vin v JOIN commande c ON c.n_vin = v.n_vin
JOIN buveur b ON b.n_buveur = c.n_buveur
WHERE v.cru = 'POMMARD';
-- 2 bis 
SELECT DISTINCT c.n_buveur n , b.nom
FROM vin v , commande c , buveur b
WHERE c.n_vin = v.n_vin
AND b.n_buveur = c.n_buveur
AND v.cru = 'POMMARD';

-- 3 : viticulteurs à qui ’DUPOND’ a command e du vin
SELECT DISTINCT vit.n_viticulteur n , vit .nom
FROM viticulteur vit JOIN vin v ON v.n_viticulteur = vit.n_viticulteur
JOIN commande c ON c.n_vin = v.n_vin
JOIN buveur b ON b.n_buveur = c.n_buveur
WHERE b.nom = 'DUPOND';
-- 3 bis
SELECT DISTINCT vit.n_viticulteur n , vit .nom
FROM viticulteur vit , vin v , commande c , buveur b
WHERE v.n_viticulteur = vit.n_viticulteur
AND c.n_vin = v.n_vin
AND b.n_buveur = c.n_buveur
AND b.nom = 'DUPOND';

-- 4 : viticulteurs qui habitent la même ville qu’un de leurs clients
SELECT DISTINCT vit.n_viticulteur n , vit.nom
FROM viticulteur vit NATURAL JOIN vin v 
NATURAL JOIN commande c JOIN buveur b ON c.n_buveur = b.n_buveur
WHERE b.b_ville = vit.v_ville;

-- 5 : buveurs qui n’ont rien commande.
-- a
SELECT DISTINCT n_buveur , nom
FROM buveur
EXCEPT (
SELECT DISTINCT b.n_buveur , b.nom
FROM commande c JOIN buveur b ON c.n_buveur = b.n_buveur
)
--b
SELECT DISTINCT b.n_buveur , b.nom
FROM buveur b 
WHERE NOT EXISTS (
SELECT DISTINCT b.n_buveur , b.nom
FROM commande c 
WHERE c.n_buveur = b.n_buveur
)
-- c
SELECT DISTINCT b.n_buveur , b.nom
FROM commande c RIGHT OUTER JOIN buveur b ON c.n_buveur = b.n_buveur
WHERE c.n_buveur IS NULL;

-- 6 Liste des crus qui ont ete commandes en quantite inferieure à 12
SELECT DISTINCT v.cru cru , sum(c.c_qte)
FROM commande c NATURAL JOIN vin v
GROUP BY v.cru
HAVING sum(c.c_qte) < 12;

-- 7 buveurs qui n’ont commande que des vins de la region de ’BOURGOGNE
-- a
SELECT DISTINCT b.n_buveur , b.nom
FROM vin v NATURAL JOIN commande c JOIN buveur b ON c.n_buveur = b.n_buveur
EXCEPT (
SELECT DISTINCT b.n_buveur , b.nom
FROM vin v NATURAL JOIN commande c JOIN buveur b ON c.n_buveur = b.n_buveur
WHERE v.region <> 'BOURGOGNE'
)
--b
SELECT DISTINCT b.n_buveur , b.nom
FROM buveur b
WHERE EXISTS (
SELECT DISTINCT *
FROM vin v NATURAL JOIN commande c
WHERE v.region <> 'BOURGOGNE' and b.n_buveur = c.n_buveur
);

-- 8 Num ́eros et noms des buveurs qui n’ont command ́e que des vins des r ́egions de ’BOURGOGNE’ et de ’BORDEAUX’,
-- a
SELECT DISTINCT b.n_buveur, b.nom
FROM vin v NATURAL JOIN commande c NATURAL JOIN buveur b
WHERE b.n_buveur IN (
    SELECT n_buveur
    FROM commande NATURAL JOIN vin
	WHERE vin.region = 'BOURGOGNE'
) AND
b.n_buveur IN (
    SELECT n_buveur
    FROM commande NATURAL JOIN vin
	WHERE vin.region = 'BORDEAUX'
);
--b 
SELECT DISTINCT b.n_buveur, b.nom 
FROM vin v NATURAL JOIN commande c 
NATURAL JOIN buveur b
WHERE v.region = 'BOURGOGNE' 
AND b.n_buveur = ANY
(
    SELECT n_buveur
    FROM commande NATURAL JOIN vin
	WHERE vin.region = 'BORDEAUX'
); 
-- 9 villes dans lesquelles se trouvent soit un viticulteur soit un buveur.
SELECT DISTINCT b_ville as ville 
FROM 
(
    SELECT DISTINCT b_ville
    FROM buveur 
) 
UNION
(
    SELECT DISTINCT v_ville
    FROM viticulteur
)



-- ========================== Partie 3 : QUESTIONS BONUS ==========================
-- 8 
SELECT COUNT(ville) as villes_de_buveurs
FROM 
(
	SELECT DISTINCT b_ville as ville 
	FROM buveur
)
-- 9 Quantit ́e totale des vins command ́es en 2002
SELECT COUNT(n_vin) as vin_2002
FROM 
(
	SELECT DISTINCT n_vin 
	FROM commande c
    WHERE extract(year from c.c_date) = '2002'
)

-- 10 viticulteurs diff ́erents de chaque r ́egion.
SELECT COUNT(v.n_viticulteur) as nombre_de_viticulteurs , v.region
FROM viticulteur NATURAL JOIN vin v 
GROUP BY v.region

-- 11 Nombre de vins diff ́erents command ́es par chaque buveur.
SELECT b.n_buveur , b.nom , 
	   COUNT(v.n_vin) as nombre_de_vins_commandes
FROM buveur b , vin v , commande c
WHERE c.n_vin = v.n_vin
AND b.n_buveur = c.n_buveur
GROUP BY b.n_buveur , b.nom
ORDER BY b.n_buveur

-- 12 Quantit ́e de vin moyenne vendue par un viticulteur en ’BOURGOGNE’.
SELECT vit.nom , vit.n_viticulteur , 
		AVG(c.c_qte) as quantite_moyenne_vendue
FROM viticulteur vit , vin v , commande c
WHERE v.n_viticulteur = vit.n_viticulteur
AND c.n_vin = v.n_vin
AND v.region = 'BOURGOGNE'
GROUP BY vit.nom , vit.n_viticulteur