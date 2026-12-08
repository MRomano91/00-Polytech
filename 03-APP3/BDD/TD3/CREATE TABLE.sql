CREATE TABLE Billet (
n_billet INTEGER ,
n_spectacle INTEGER ,
date_spectacle DATE ,
n_salle INTEGER ,
nom_client CHAR (25) NOT NULL ,
CONSTRAINT pk_billet PRIMARY KEY ( n_billet , n_spectacle , date_spectacle ) ,
CONSTRAINT fk_billet_representation FOREIGN KEY ( n_spectacle , date_spectacle ) REFERENCES Representation
ON DELETE CASCADE ,
CONSTRAINT fk_billet_salle
FOREIGN KEY ( n_salle ) REFERENCES Salle
ON UPDATE CASCADE

-- si la salle d' une r e p r e s e n t a t i o n est reprogrammee

);

CREATE TABLE Representation (
n_spectacle INTEGER ,
date_spectacle DATE ,
n_salle INTEGER ,
prix INTEGER ,
CONSTRAINT pk_representation PRIMARY KEY ( n_spectacle , date_spectacle ) ,
CONSTRAINT fk_representation_spectacle FOREIGN KEY (n_spectacle) REFERENCES Spectacle
ON DELETE CASCADE ,
-- si un spectacle est supprimE , ses representation le sont egalement
CONSTRAINT fk_representation_salle FOREIGN KEY (n_salle) REFERENCES Salle
ON DELETE RESTRICT ,
-- si une salle est indisponible , on peut reprogrammer la representation ailleurs
CONSTRAINT dom_prix_representation CHECK ( prix > 50 and prix < 300)
);

CREATE TABLE Salle (
n_salle INTEGER ,
nb_places INTEGER ,
CONSTRAINT pk_salle PRIMARY KEY ( n_salle ) ,
CONSTRAINT dom_places_salle CHECK ( nb_places > 100 and nb_places < 500)
);

CREATE TABLE Spectacle (
n_spectacle INTEGER ,
nom CHAR (30) NOT NULL ,
duree INTEGER ,
type_spect CHAR (10) ,
CONSTRAINT pk_spectacle PRIMARY KEY ( n_spectacle ) ,
CONSTRAINT dom_duree_spectacle CHECK ( duree > 1 AND duree < 4) ,
CONSTRAINT dom_type_spectacle CHECK ( type_spect IN ( 'theatre ', 'danse ', 'concert '))
);