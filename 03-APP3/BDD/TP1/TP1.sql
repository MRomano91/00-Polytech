-- ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤ PARTIE A ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤

-- ========================== 1.2 : Notion de table ==========================

---------------------------- CREER UNE TABLE : ----------------------------

CREATE TABLE t_etudiant (
pk_num_secu CHAR (13) PRIMARY KEY ,
ck_num_etu VARCHAR (20) UNIQUE NOT NULL ,
nom VARCHAR (50) ,
prenom VARCHAR (50) ) ;

-- Dif CHAR/VARCHAR :
-- CHAR(n) prévois un espace de stokage pour EXACTEMENT n char
-- VARCHAR prévois un espace de stokage pour JUSQU'A n char

---------------------------- ALIMENTER UNE TABLE : ----------------------------

INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES ('1840791123456', 'DUP1840703', 'Dupont', 'Pierre');
--RETIREZ LES ESPACES INUTILES ENTRE LES GILLEMETS : Dépassement de la taille allouée
INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES ('2850460789101', 'DUC2850428', 'Durand', 'Catherine');

---------------------------- INTEROGER UNE TABLE : ----------------------------
SELECT pk_num_secu , ck_num_etu , nom , prenom FROM t_etudiant ;
SELECT * FROM t_etudiant ;
SELECT nom , prenom FROM t_etudiant ;

-- ========================== 1.3 : Notion de contrainte d’intégrité ==========================

---------------------------- CONTRAINTE DE DOMAINE : ----------------------------

INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES (' 1861175951357 ', ' DUP2861128DESLETTRESENPLUS ', 'Dupond ', 'Paul ');
--ERROR : Dépassement de la taille allouée, l'attribut pk_num_secu ne peut pas contenir plus de 13 char,
-- et l'attribut ck_num_etu ne peut pas contenir plus de 20 char.
-- Les valeurs dépassent la taille prévue donc le système refuse l'insertion.

DROP TABLE t_etudiant ;

-- On ajoute des contraintes NOT NULL aux attributs nom et prenom pour contraindre 
-- la présence de ces informations lors de l'insertion d'un nouvel étudiant.
CREATE TABLE t_etudiant (
pk_num_secu CHAR (13) PRIMARY KEY ,
ck_num_etu VARCHAR (20) UNIQUE NOT NULL ,
nom VARCHAR (50) NOT NULL ,
prenom VARCHAR (50) NOT NULL) ;

INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES ('1840791123456', 'DUP1840703', 'Dupont', 'Pierre');
INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES ('2850460789101', 'DUC2850428', 'Durand', 'Catherine');

---------------------------- CONTRAINTE DE CLE : ----------------------------

INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES ('1840791123456', 'DUL1840703', 'Dupont', 'Laurent');
-- OUT : Error 23505 duplicate key value violates unique constraint "t_etudiant_pkey"
-- Raison : La valeur '1840791123456' de l'attribut pk_num_secu existe déjà dans la table t_etudiant.

INSERT INTO t_etudiant ( ck_num_etu , nom , prenom )
VALUES ('DUL2820314', 'Duchemin', 'Lila');
-- OUT : Error 23502 null value in column "pk_num_secu" of relation "t_etudiant" violates not-null constraint
-- Raison : L'attribut pk_num_secu est une clé primaire, il ne peut pas être null : Il est clé primaire.

INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES ('1840760147523', 'DUP1840703', 'Dupont', 'Paul');
-- OUT : Error 23505 duplicate key value violates unique constraint "t_etudiant_ck_num_etu_key"
-- Raison : La valeur 'DUP1840703' de l'attribut ck_num_etu existe déjà dans la table t_etudiant.

INSERT INTO t_etudiant ( pk_num_secu , ck_num_etu , nom , prenom )
VALUES ('2820360978862', 'DUL2820314', 'Duchemin', 'Lila');
-- AUCUN PROBLEME !
-- Raison : Les valeurs des attributs pk_num_secu et ck_num_etu n'ont jamais été rentré dans la table t_etudiant.

SELECT * FROM t_etudiant ;

-- ========================== 1.4 : Notion de référence ==========================

---------------------------- CLE ETRANGERE : ----------------------------
CREATE TABLE t_inscription (
pk_code_ue CHAR (4) NOT NULL ,
fk_code_etu CHAR (13) NOT NULL ,
PRIMARY KEY ( pk_code_ue , fk_code_etu ) ,
FOREIGN KEY ( fk_code_etu ) REFERENCES t_etudiant ( pk_num_secu ) );

INSERT INTO t_inscription ( pk_code_ue , fk_code_etu )
VALUES ('IBD', '2820360978862');
-- AUCUN PROBLEME !
INSERT INTO t_inscription ( pk_code_ue , fk_code_etu )
VALUES ('IPF ', ' 2820360978862 ');
-- AUCUN PROBLEME !
INSERT INTO t_inscription ( pk_code_ue , fk_code_etu )
VALUES ('IPI ', ' 2820360978862 ');
-- AUCUN PROBLEME !

-- Raison : La valeur '2820360978862' a le bon type et de l'attribut fk_code_etu existe dans la table t_etudiant.
-- et les valeurs du couple (pk_code_ue,fk_code_etu) sont bien uniques dans la table t_inscription.
-- Explication : inscrition de l'étudiant '2820360978862'(Duchemin Lila) dans plusieurs UE différentes : IBD, IPF, IPI.

----------------------------- Contraintes d’intégrité référentielle : -----------------------------

INSERT INTO t_inscription ( pk_code_ue , fk_code_etu )
VALUES ('IBD', '1840791123456');
-- AUCUN PROBLEME !
INSERT INTO t_inscription ( pk_code_ue , fk_code_etu )
VALUES ('IBD', '2850460789101');
-- AUCUN PROBLEME !
INSERT INTO t_inscription ( pk_code_ue , fk_code_etu )
VALUES ('IBD', '1700792001278');
-- OUT : Error 23503 insert or update on table "t_inscription" violates foreign key constraint "t_inscription_fk_code_etu_fkey"
-- Raison : La valeur '1700792001278' de l'attribut fk_code_etu n'existe pas dans la table t_etudiant.

-- ========================= 1.5 : Notion de projection, de restriction et de jointure ==========================

---------------------------- PROJECTION : ----------------------------

SELECT nom , prenom
FROM t_etudiant ;
-- Elle est appelé projection car on projette la table uniquement sur 
-- certaines colonnes de la table t_etudiant : nom et prenom.

SELECT pk_num_secu , nom
FROM t_etudiant ;
-- Projection des colonnes pk_num_secu et nom de la table t_etudiant.

---------------------------- RESTRICTION : ----------------------------

SELECT nom , prenom
FROM t_etudiant
WHERE nom = 'Dupont ';
-- Elle est appelé restriction car on restreint la table t_etudiant
-- aux tuples (lignes) dont la valeur de l'attribut nom est 'Dupont '.

SELECT nom , prenom
FROM t_etudiant
WHERE pk_num_secu = '2850460789101';
-- permet de récupérer le nom et le prénom de l'étudiant dont le numéro de sécurité sociale est '2850460789101'.

---------------------------- JOINTURE : ----------------------------

SELECT nom , pk_code_ue
FROM t_etudiant JOIN t_inscription ON pk_num_secu = fk_code_etu ;
-- est une jointure entre les tables t_etudiant et t_inscription
-- car on combine les informations des deux tables en fonction de la condition spécifiée.

SELECT nom , prenom
FROM t_etudiant JOIN t_inscription ON pk_num_secu = fk_code_etu 
WHERE pk_code_ue = 'IBD' ;
-- donne la liste des étudiants inscrits à l'UE 'IBD'

----------------------------- Produit cartésien : --------------------------

SELECT nom , pk_code_ue
FROM t_etudiant , t_inscription ;
-- Le résultat est le produit cartésien des deux tables t_etudiant et t_inscription
-- car chaque ligne de la table t_etudiant est combinée avec chaque ligne de la table t_inscription,
-- ce qui produire un grand nombre de combinaisons.

-- la différence avec la jointure est que dans la jointure, on spécifie une condition pour combiner les lignes des deux tables,
-- tandis que dans le produit cartésien, toutes les combinaisons possibles sont générées sans condition.

-- ========================== 1.6 : Notion de fonction et d’agr ́egation ==========================

---------------------------- Réinitialisation de la base de données : ----------------------------

DELETE FROM t_etudiant ;
-- OUT : Error 23503 update or delete on table "t_etudiant" violates foreign 
-- key constraint "t_inscription_fk_code_etu_fkey" on table "t_inscription"
-- Raison : On ne peut pas supprimer des étudiants qui sont référencés dans la table t_inscription à 
-- cause de la contrainte de clé étrangère sur le numéro de sécurité sociale (fk_code_etu).

-- Insertion des données

---------------------------- Fonctions : ----------------------------

SELECT COUNT ( pk_code_ue )
FROM t_inscription
WHERE fk_code_etu = '1';
-- Compte le nombre d'inscriptions (pk_code_ue) pour l'étudiant avec le numéro de sécurité sociale '1'.
-- Le resultat est 6.

---------------------------- Agrégation : ----------------------------

SELECT pk_code_ue , COUNT ( fk_code_etu )
FROM t_inscription
GROUP BY pk_code_ue
ORDER BY COUNT ( fk_code_etu );
-- Compte le nombre d'étudiants inscrits (fk_code_etu) pour chaque UE (pk_code_ue).
-- Le résultat est trié par le nombre d'inscriptions croissant.

-- ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤ PARTIE B ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤

-- ================= 2.1 Création de la base de données sans contraintes ==================

-- 2.1.1 Question 1 :
CREATE TABLE livre
( id_livre SMALLINT ,
titre VARCHAR (30) ,
date_creation SMALLINT );

CREATE TABLE exemplaire
( id_exemplaire SMALLINT ,
date_acquisition SMALLINT ,
annee_edition SMALLINT ,
id_livre SMALLINT );

CREATE TABLE abonne
( id_abonne SMALLINT ,
nom_abonne VARCHAR (20) ,
date_naissance DATE,
date_adhesion DATE );

-- 2.1.2 Question 2 :

INSERT INTO LIVRE ( id_livre , titre , date_creation )
VALUES (1 , 'Idées noires' ,1931) ;
INSERT INTO LIVRE ( id_livre , titre )
VALUES (1 , 'Le grand tsar blanc');
SELECT * from LIVRE ;

INSERT INTO exemplaire ( id_exemplaire , date_acquisition , annee_edition , id_livre )
VALUES (1 ,1995 ,1990 ,4) ;
INSERT INTO exemplaire ( id_exemplaire , date_acquisition , annee_edition , id_livre )
VALUES (2 ,1995 ,1991 ,6) ;
SELECT * from EXEMPLAIRE ;

INSERT INTO abonne ( id_abonne , nom_abonne , date_naissance , date_adhesion )
VALUES (1 , 'Dupond','1973-05-15','2010-10-09');
INSERT INTO abonne ( id_abonne , nom_abonne , date_naissance , date_adhesion )
VALUES (2 , 'Schmidt','2011-10-01','1959-04-01');

SELECT * from abonne ;

-- ================= 2.2 Création de la base de données avec contraintes ==================

-- 2.2.1 Question 3 :

DROP TABLE LIVRE ;
DROP TABLE EXEMPLAIRE ;
DROP TABLE ABONNE ;

-- 2.2.2 Question 4 :

CREATE TABLE livre
( id_livre SMALLINT ,
titre VARCHAR (30) ,
date_creation SMALLINT NOT NULL , -- (b) date_creation ne peut pas être NULL
PRIMARY KEY (id_livre) ); -- (a) id_livre est la clé primaire de la table livre

CREATE TABLE exemplaire
( id_exemplaire SMALLINT ,
date_acquisition SMALLINT NOT NULL , -- (d) date_acquisition ne peut pas être NULL
annee_edition SMALLINT NOT NULL ,    -- (d) annee_edition ne peut pas être NULL
id_livre SMALLINT ,
PRIMARY KEY (id_exemplaire) -- (c) id_exemplaire est la clé primaire de la table exemplaire
FOREIGN KEY (id_livre) REFERENCES livre (id_livre) );
-- (e) id_livre est une clé étrangère référencant id_livre dans la table livre

CREATE TABLE abonne
( id_abonne SMALLINT ,
nom_abonne VARCHAR (20) NOT NULL, -- (g) nom_abonne ne peut pas être NULL
date_naissance DATE NOT NULL ,    -- (g) date_naissance ne peut pas être NULL
date_adhesion DATE NOT NULL ,     -- (g) date_adhesion ne peut pas être NULL
PRIMARY KEY (id_abonne) , -- (f) id_abonne est la clé primaire de la table abonne
CONSTRAINT check_date check (date_adhesion > date_naissance) );
-- (h) contrainte CHECK pour s'assurer que date_adhesion est postérieure à date_naissance

-- 2.2.3 Question 5 :

INSERT INTO livre ( id_livre , titre , date_creation )
VALUES (1 , 'Idées noires' ,1931) ;
INSERT INTO livre ( id_livre , titre )
VALUES (1 , 'Le grand tsar blanc');
-- OUT : Error 23502 null value in column "date_creation" of relation "livre" violates not-null constraint
-- Raison : L'attribut date_creation est défini avec la contrainte NOT NULL,
-- donc il ne peut pas contenir de valeur NULL lors de l'insertion d'un nouveau livre.
-- De plus, on ne peut pas insérer deux livres avec le même id_livre car c'est une clé primaire.
-- Solution : 
INSERT INTO livre ( id_livre , titre , date_creation )
VALUES (2 , 'Le grand tsar blanc' , 1995);
SELECT * from livre ;

INSERT INTO exemplaire ( id_exemplaire , date_acquisition , annee_edition , id_livre )
VALUES (1 ,1995 ,1990 ,4) ;
INSERT INTO exemplaire ( id_exemplaire , date_acquisition , annee_edition , id_livre )
VALUES (2 ,1995 ,1991 ,6) ;
SELECT * from exemplaire ;

INSERT INTO abonne ( id_abonne , nom_abonne , date_naissance , date_adhesion )
VALUES (1 , 'Dupond','1973-05-15','2010-10-09');
INSERT INTO abonne ( id_abonne , nom_abonne , date_naissance , date_adhesion )
VALUES (2 , 'Schmidt','2011-10-01','1959-04-01');
-- OUT : Error 23514 new row for relation "abonne" violates check constraint "check_date"
-- Raison : La contrainte CHECK sur la table abonne stipule que la date d'adhésion 
-- doit être postérieure à la date de naissance.
-- Solution :
INSERT INTO abonne ( id_abonne , nom_abonne , date_naissance , date_adhesion )
VALUES (2 , 'Schmidt','1959-04-01','2011-10-01');

SELECT * from abonne ;

-- 2.2.4 Question 6 :

CREATE TABLE auteur ( 
    id_auteur SMALLINT PRIMARY KEY,  
-- id_auteur est souligné, on ajoute donc une contrainte de clé primaire 
    nom_auteur VARCHAR(30) NOT NULL, 
    prenom_auteur VARCHAR(30) NOT NULL 
); 

-- classe d’association ecrit, permet de représenter l’association de cardinalité de type n / m entre les auteurs et les livres qu’ils écrivent :  
CREATE TABLE ecrit ( 
    id_auteur SMALLINT, 
    id_livre SMALLINT, 
    PRIMARY KEY (id_auteur, id_livre), 
    FOREIGN KEY (id_auteur) REFERENCES Auteur(id_auteur), 
    FOREIGN KEY (id_livre) REFERENCES livre(id_livre) 
);  
  -- flèche vers auteur et livre represente des liens de clés étrangères 
  -- d'où la création préalable des tables auteur et livre 

CREATE TABLE mot_cle ( 
    id_motcle SMALLINT PRIMARY KEY,    motcle VARCHAR(20) NOT NULL 
); 

-- classe d’association decrit, permet de représenter l’association de cardinalité de type n/m entre des mot_cle et les livres qu’ils décrivent : 
 CREATE TABLE decrit ( 
    id_motcle SMALLINT, 
    id_livre SMALLINT, 
    PRIMARY KEY (id_motcle, id_livre), 
    FOREIGN KEY (id_motcle) REFERENCES MotCle(id_motcle), 
    FOREIGN KEY (id_livre) REFERENCES livre(id_livre) 
); 

CREATE TABLE genre ( 
    id_genre SMALLINT PRIMARY KEY, 
    genre VARCHAR(20) NOT NULL 
); 

-- classe d’association correspond, permet de représenter l’association de cardinalité de type n/m entre les différents genres de littérature et les livre qui leurs correspondent :  
 CREATE TABLE correspond ( 
    id_genre SMALLINT, 
    id_livre SMALLINT, 
    PRIMARY KEY (id_genre, id_livre), 
    FOREIGN KEY (id_genre) REFERENCES Genre(id_genre), 
    FOREIGN KEY (id_livre) REFERENCES livre(id_livre) 
); 

-- classe d’association emprunte, permet de représenter l’association de cardinalité de type n/m entre les abonnés et les exemplaires qu’ils empruntent : 
CREATE TABLE emprunte ( 
    id_abonne SMALLINT, 
    id_exemplaire SMALLINT, 
    date_retour DATE, 
    PRIMARY KEY (id_abonne, id_exemplaire, date_emprunt), 
    FOREIGN KEY (id_abonne) REFERENCES abonne(id_abonne), 
    FOREIGN KEY (id_exemplaire) REFERENCES exemplaire(id_exemplaire) 
); 

CREATE TABLE editeur ( 
    id_editeur SMALLINT PRIMARY KEY, 
    nom_editeur VARCHAR(30) NOT NULL, 
    adresse_editeur VARCHAR(100), 
); 

-- la table éditeur étant déjà créée, il suffit de l’altérer en y ajoutant une colonne id_editeur et une contrainte de clé étrangère  
ALTER TABLE editeur 
ADD COLUMN id_editeur INTEGER, -- ajout d’une nouvelle colonne 
ADD CONSTRAINT fk_abonne_ville  -- ajout d’une nouvelle contrainte de clé primaire 
FOREIGN KEY (id_editeur) REFERENCES Editeur(id_editeur); 

-- 2.3.1 Question 7 : 

ALTER TABLE editeur 
ADD COLUMN email VARCHAR(20); 

-- 2.3.2 Question 8 : 

ALTER TABLE exemplaire 
ALTER COLUMN date_acquisition SET NOT NULL; -- modification de la colonne pour la SET à NOT NULL 

-- 2.3.3 Question 9 : 

ALTER TABLE emprunte 
ALTER COLUMN date_retour SET DEFAULT '2021-01-01';  
-- on assigne la valeur ‘2021-01-01’ par défaut à la colonne 

-- 2.3.4 Question 10 :

----------------------------Table LIVRE ----------------------------
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (1,'Idées noires',1931);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (2,'Le grand tsar blanc',1912);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (3,'Lear La mer',1953);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (4,'Le pion blanc des présages',1895);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (5,'Métro pour l enfer',1964);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (6,'La reine des sortilèges',1845);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (7,'Alexandre Nevsky',1820);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (8,'L homme qui rit',2001);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (9,'Les travailleurs de la mer',1842);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (10,'Hernani',1830);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (11,'Le réseau',1974);
INSERT INTO LIVRE (id_livre, titre, date_creation) VALUES (12,'Le réseau (édition 2)',1982);

---------------------------- Table EXEMPLAIRE ----------------------------
INSERT INTO EXEMPLAIRE (id_exemplaire, date_acquisition, annee_edition, id_livre)
VALUES (1,1995,1990,4);
INSERT INTO EXEMPLAIRE (id_exemplaire, date_acquisition, annee_edition, id_livre)
VALUES (2,1998,1991,6);
INSERT INTO EXEMPLAIRE (id_exemplaire, date_acquisition, annee_edition, id_livre)
VALUES (3,2003,2002,11);
INSERT INTO EXEMPLAIRE (id_exemplaire, date_acquisition, annee_edition, id_livre)
VALUES (4,2005,2004,8);
INSERT INTO EXEMPLAIRE (id_exemplaire, date_acquisition, annee_edition, id_livre)
VALUES (5,2010,2009,10);

----------------------------Table ABONNE ----------------------------
INSERT INTO ABONNE (id_abonne, nom_abonne, date_naissance, date_adhesion)
VALUES (1,'Dupond','1973-05-15','2010-10-09');
INSERT INTO ABONNE (id_abonne, nom_abonne, date_naissance, date_adhesion)
VALUES (2,'Schmidt','1959-04-01','2011-10-01');
INSERT INTO ABONNE (id_abonne, nom_abonne, date_naissance, date_adhesion)
VALUES (3,'Martin','1985-12-22','2020-02-01');
INSERT INTO ABONNE (id_abonne, nom_abonne, date_naissance, date_adhesion)
VALUES (4,'Brun','1990-03-12','2022-06-15');

----------------------------Table EDITEUR ----------------------------
INSERT INTO EDITEUR (id_editeur, nom, email)
VALUES (1,'Gallimard','contact@gallimard.fr');
INSERT INTO EDITEUR (id_editeur, nom, email)
VALUES (2,'Flammarion','info@flammarion.fr');
INSERT INTO EDITEUR (id_editeur, nom, email)
VALUES (3,'Hachette','service@hachette.fr');

----------------------------Table EMPRUNTE ----------------------------
INSERT INTO EMPRUNTE (id_abonne, id_exemplaire, date_emprunt, date_retour)
VALUES (1,3,'2020-12-15','2021-01-01');
INSERT INTO EMPRUNTE (id_abonne, id_exemplaire, date_emprunt, date_retour)
VALUES (2,1,'2021-02-10','2021-03-01');
INSERT INTO EMPRUNTE (id_abonne, id_exemplaire, date_emprunt, date_retour)
VALUES (3,4,'2023-06-12','2023-07-05');

----------------------------Table AUTEUR ----------------------------
INSERT INTO AUTEUR (id_auteur, nom, prenom)
VALUES (1,'Eddings','David');
INSERT INTO AUTEUR (id_auteur, nom, prenom)
VALUES (2,'Hugo','Victor');
INSERT INTO AUTEUR (id_auteur, nom, prenom)
VALUES (3,'Brumark','Annika');
INSERT INTO AUTEUR (id_auteur, nom, prenom)
VALUES (4,'Tolkien','John');

----------------------------Table GENRE ----------------------------
INSERT INTO GENRE (id_genre, nomgenre)
VALUES (1,'Roman');
INSERT INTO GENRE (id_genre, nomgenre)
VALUES (2,'BD');
INSERT INTO GENRE (id_genre, nomgenre)
VALUES (3,'Poésie');

----------------------------Table CORRESPOND ----------------------------
INSERT INTO CORRESPOND (id_livre, id_genre)
VALUES (1,2);
INSERT INTO CORRESPOND (id_livre, id_genre)
VALUES (2,1);
INSERT INTO CORRESPOND (id_livre, id_genre)
VALUES (5,1);
INSERT INTO CORRESPOND (id_livre, id_genre)
VALUES (8,1);
INSERT INTO CORRESPOND (id_livre, id_genre)
VALUES (11,1);

----------------------------Table ECRIT ----------------------------
INSERT INTO ECRIT (id_auteur, id_livre)
VALUES (1,5);
INSERT INTO ECRIT (id_auteur, id_livre)
VALUES (2,9);
INSERT INTO ECRIT (id_auteur, id_livre)
VALUES (3,11);
INSERT INTO ECRIT (id_auteur, id_livre)
VALUES (4,6);

----------------------------Table MOT_CLE ----------------------------
INSERT INTO MOT_CLE (id_mot, motcle)
VALUES (1,'cinéma');
INSERT INTO MOT_CLE (id_mot, motcle)
VALUES (2,'aventure');
INSERT INTO MOT_CLE (id_mot, motcle)
VALUES (3,'drame');
INSERT INTO MOT_CLE (id_mot, motcle)
VALUES (4,'fantasy');

----------------------------Table DECRIT ----------------------------
INSERT INTO DECRIT (id_livre, id_mot)
VALUES (11,1);
INSERT INTO DECRIT (id_livre, id_mot)
VALUES (5,4);
INSERT INTO DECRIT (id_livre, id_mot)
VALUES (9,3);
INSERT INTO DECRIT (id_livre, id_mot)
VALUES (2,2);


-- ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤ PARTIE C ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤

-- 3.1 Question 1
SELECT * FROM LIVRE WHERE titre = "Le réseau";

-- 3.2 Question 2
SELECT id_exemplaire FROM EMPRUNTE WHERE id_abonne = 3;

-- 3.3 Question 3
SELECT id_exemplaire FROM EXEMPLAIRE WHERE date_acquisition = 2003;

-- 3.4 Question 4
SELECT nom FROM EDITEUR ED INNER JOIN EXEMPLAIRE EX ON ED.id_editeur = EX.id_editeur;
// ou SELECT nom FROM EDITEUR NATURAL JOIN EXEMPLAIRE;

-- 3.5 Question 5
SELECT id_exemplaire FROM EXEMPLAIRE NATURAL JOIN LIVRE WHERE titre = "Le grand tsar blanc";

-- 3.6 Question 6
SELECT id_livre FROM LIVRE L 
INNER JOIN CORRESPOND C ON L.id_livre = C.id_livre
INNER JOIN GENRE G ON C.id_genre = G.id_genre
WHERE G.nomGenre = "BD";

-- 3.7 Question 7
SELECT id_livre FROM ECRIT E 
INNER JOIN AUTEUR A ON E.id_auteur = A.id_auteur
WHERE A.prenom = "David" AND A.nom = "Eddings";

-- 3.8 Question 8
SELECT nom FROM AUTEUR
NATURAL JOIN ECRIT
NATURAL JOIN CORRESPOND
NATURAL JOIN GENRE
WHERE nomGenre = "BD" AND nom IN (  SELECT nom FROM AUTEUR
                                    NATURAL JOIN ECRIT
                                    NATURAL JOIN CORRESPOND
                                    NATURAL JOIN GENRE
                                    WHERE nomGenre = "Roman");

-- 3.9 Question 9
SELECT nom FROM AUTEUR
NATURAL JOIN ECRIT
NATURAL JOIN LIVRE
NATURAL JOIN CORRESPOND
NATURAL JOIN GENRE
WHERE nomGenre = "BD" OR nomGenre = "Roman";

-- 3.10 Question 10
SELECT nom FROM AUTEUR
NATURAL JOIN ECRIT
NATURAL JOIN LIVRE
NATURAL JOIN CORRESPOND
NATURAL JOIN GENRE
WHERE nomGenre = "Roman" AND nom NOT IN (SELECT nom FROM AUTEUR
                                        NATURAL JOIN ECRIT
                                        NATURAL JOIN LIVRE
                                        NATURAL JOIN CORRESPOND
                                        NATURAL JOIN GENRE
                                        WHERE nomGenre = "BD");

-- 3.11 Question 11
SELECT L.titre FROM LIVRE L 
INNER JOIN CORRESPOND C ON L.id_livre = C.id_livre
INNER JOIN EXEMPLAIRE E ON L.id_livre = E.id_livre
INNER JOIN GENRE G ON C.id_genre = G.id_genre
INNER JOIN DECRIT D ON L.id_livre = D.id_livre
INNER JOIN MOT_CLE MC ON D.id_motcle = MC.id_motcle
WHERE G.nomGenre = "Roman" ANS MC.motcle = "cinéma";

-- 3.12 Question 12
SELECT AB.nom FROM ABONNE AB
INNER JOIN EMPRUNTE EM ON AB.id_abonne = EM.id_abonne
INNER JOIN EXEMPLAIRE EX ON EM.id_exemeplaire = EX.id_exemeplaire
INNER JOIN LIVRE LI ON EX.id_livre = LI.id_livre
INNER JOIN ECRIT EC ON EX.id_livre = EC.id_livre
INNER JOIN AUTEUR AU ON EC.id_auteur = AU.id_auteur
WHERE LI.titre = "Le réseau" AND AU.nom = "Brumark" AND AU.prenom = "Annika";

-- 3.13 Question 13
SELECT L2.titre FROM LIVRE L2 
INNER JOIN EXEMPLAIRE EX2 ON L2.id_livre = EX2.id_livre
INNER JOIN EDITEUR ED ON EX2.id_editeur = ED.id_editeur
INNER JOIN EXEMPLAIRE EX1 ON ED.id_editeur = EX1.id_editeur
INNER JOIN LIVRE L1 ON EX1.id_livre = L1.id_livre
WHERE L1.id_livre != L2.id_livre AND L1.titre = "Les travailleur de la mer";