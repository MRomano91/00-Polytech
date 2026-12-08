-- ###################################################################
-- # Application : SQL script
-- # File        : create_diagnostic.sql
-- # Author      : Asma BERRIRI
-- # Function    : structure de la base de données disagnostic
-- ###################################################################



--DROP TABLE IF EXISTS t_Diagnostic;
--DROP TABLE IF EXISTS t_Diagnostic_details;
--DROP VIEW IF EXISTS v_Medecin;
--DROP TABLE IF EXISTS t_Medecin;
--DROP VIEW IF EXISTS v_Patient;
--DROP TABLE IF EXISTS t_Patient;
--DROP TABLE IF EXISTS t_Personne;
--DROP TABLE IF EXISTS t_Specialite;

CREATE TABLE t_Specialite(
   code_specialite INTEGER,
   libelle VARCHAR(50) NOT NULL,
   CONSTRAINT pk_Spe PRIMARY KEY (code_specialite));

CREATE TABLE t_Personne(
   code_personne INTEGER,
   nom VARCHAR(50) NOT NULL,
   prenom VARCHAR(50),
   CONSTRAINT pk_Per PRIMARY KEY (code_personne));
      
CREATE TABLE t_Patient(
   code_patient INTEGER,
   CONSTRAINT pk_Pat PRIMARY KEY (code_patient),
   CONSTRAINT fk_Pat_code_patient FOREIGN KEY (code_patient)
      REFERENCES t_Personne (code_personne)); 
   
CREATE TABLE t_Medecin(
   code_medecin INTEGER,
   specialite_1 INTEGER NOT NULL,
   specialite_2 INTEGER,
   nb_cas INTEGER,
   CONSTRAINT pk_Med_code_medecin PRIMARY KEY (code_medecin),
   CONSTRAINT fk_Med_code_medecin FOREIGN KEY (code_medecin)
      REFERENCES t_Personne (code_personne),
   CONSTRAINT fk_Med_specialite_1 FOREIGN KEY (specialite_1)
      REFERENCES t_Specialite(code_specialite),
   CONSTRAINT fk_Med_specialite_2 FOREIGN KEY (specialite_2)
      REFERENCES t_Specialite(code_specialite));
     
CREATE TABLE t_Diagnostic_details(
   code_diagnostic VARCHAR(3),
   maladie VARCHAR(100) NOT NULL,
   symptome_1 VARCHAR(100),
   symptome_2 VARCHAR(100),
   code_specialite INTEGER,
   CONSTRAINT pk_Dia_d PRIMARY KEY (code_diagnostic),
   CONSTRAINT fk_Dia_d_specialite FOREIGN KEY (code_specialite)
      REFERENCES t_Specialite(code_specialite)); 
   
CREATE TABLE t_Diagnostic(
   code_patient INTEGER,
   code_medecin INTEGER,
   diagnostic VARCHAR(3),
   CONSTRAINT pk_t_Dia 
      PRIMARY KEY (code_patient, code_medecin), 
   CONSTRAINT fk_t_Dia_code_patient FOREIGN KEY (code_patient)
      REFERENCES t_Patient(code_patient),
   CONSTRAINT fk_t_Dia_code_medecin FOREIGN KEY (code_medecin)
      REFERENCES t_Medecin(code_medecin),
   CONSTRAINT fk_Dia_diagnostic FOREIGN KEY (diagnostic)
      REFERENCES t_Diagnostic_details(code_diagnostic));

