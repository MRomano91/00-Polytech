package com.feteforraine;

public class Auto {
    private static int compteur = 0;
    private int id;

    private boolean onTrack ;
    private double[] coords = new double[2];
    private boolean occupied ;
    private String driverName ;
    private boolean turnedOn ;
    private boolean flashing ;
    private static final double DISTANCE_MINIMALE = 0.5f ;

    public Auto() {
        this.id = ++compteur ;
        this.onTrack = false ;
        this.coords[0] = 0.0f ;
        this.coords[1] = 0.0f ;
        this.occupied = false ;
        this.driverName = "" ;
        this.turnedOn = false ;
        this.flashing = false ;
    }

    public Auto (final double x , final double y){ //peut être private
        this.id = ++compteur ;
        this.onTrack = true ;
        this.coords[0] = x ;
        this.coords[1] = y ;
        this.occupied = false ;
        this.driverName = "" ; //ou NULL si on veut qu'il n'y ait pas d'objet
        this.turnedOn = false ;
        this.flashing = false ;
    }

    private int getId(){
        return this.id ;
    }
    public boolean estPlacee(){
        return this.onTrack ;
    }
    public boolean estOccupee(){
        return this.occupied ;
    }
    private double getCoord(final int i){
        return this.coords[i];
    }
    public boolean estAllumee(){
        return this.turnedOn ;
    }
    public boolean estClignotante(){
        return this.flashing ;
    }
    public String getNomOccupant(){
        return this.driverName ;
    }
    public static double getSquare(double number) {
		return number * number;
	}
    public double calculeDistance(Auto A2){
        return java.lang.Math.sqrt(
            getSquare(this.getCoord(0)-A2.getCoord(0))
            +getSquare(this.getCoord(1)-A2.getCoord(1)));
    }
    static double calculeDistance(Auto a1, Auto a2) {
        if (a1 == null || a2 == null) return Double.NaN;
        return a1.calculeDistance(a2);
    }
    private boolean collision(Auto A2){
        if (A2 == null) return false;
        return (this.calculeDistance(A2)<this.DISTANCE_MINIMALE);
    }
    static boolean collision(Auto a1, Auto a2) {
        if (a1 == null || a2 == null) return false;
        return a1.collision(a2);
    }
    //====================================================

    @Override                 //signal au compilateur une redéfinition de la methode
    public String toString(){
        String a = "" , b = "" , c = "" ;
        if(this.estOccupee()){
            a = " occupée (" + this.getNomOccupant() + ")" ;
        } else {
            a = " libre" ;
        }
        if(this.estAllumee()){
            b = " allumée" ;
        } else {
            b = " éteinte" ;
        }
        if(this.estClignotante()){
            c = " clignotante" ;
        } else {
            c = " non clignotante" ;
        }
        return ("("+this.getCoord(0)+","+this.getCoord(1)+")"+a+" "+b+" "+c);
    }

    @Override
    public boolean equals(Object autreObjet){
        if (this == autreObjet) return true; //même référence
        if (autreObjet == null || getClass() != autreObjet.getClass()) return false; //null ou pas même classe
        Auto autreAuto = (Auto) autreObjet;
        return this.id == autreAuto.id &&
               this.onTrack == autreAuto.onTrack &&
               this.coords[0] == autreAuto.coords[0] &&
               this.coords[1] == autreAuto.coords[1] &&
               this.occupied == autreAuto.occupied &&
               ((this.driverName == null && autreAuto.driverName == null) || 
                (this.driverName != null && this.driverName.equals(autreAuto.driverName))) &&
               this.turnedOn == autreAuto.turnedOn &&
               this.flashing == autreAuto.flashing;
    }

    //====================================================
    
    // Placer sur la piste
    public void place(double x, double y) {
        onTrack = true;
        coords[0] = x;
        coords[1] = y;
        System.out.println("Auto placée sur la piste en (" + x + ", " + y + ")");
    }

    public void eleve() {
        onTrack = false;
        occupied = false;
        driverName = null;
        turnedOn = false;
        flashing = false;
        System.out.println("Auto retirée de la piste.");
    }

    // Occuper / libérer
    public void ajouteOccupant(String driverName) {
        if (!onTrack) {
            System.out.println("Impossible d'occuper : l'auto n'est pas sur la piste !");
            return;
        }
        this.occupied = true;
        this.driverName = driverName;
        System.out.println(driverName + " occupe maintenant l'auto.");
    }

    public void enleveOccupant() {
        this.occupied = false;
        this.driverName = null;
        this.turnedOn = false;
        this.flashing = false;
        System.out.println("Auto libérée.");
    }

    // Allumer / éteindre
    public void allume() {
        if (!occupied) {
            System.out.println("Impossible d'allumer : l'auto n'est pas occupée !");
            return;
        }
        turnedOn = true;
        System.out.println("Auto allumée.");
    }

    public void eteint() {
        turnedOn = false;
        flashing = false;
        System.out.println("Auto éteinte.");
    }

    // Clignoter
    public void demarreClignotement() {
        if (!turnedOn) {
            System.out.println("Impossible de clignoter : l'auto n'est pas allumée !");
            return;
        }
        flashing = true;
        System.out.println("Auto clignotante !");
    }

    public void arreteClignotement() {
        flashing = false;
        System.out.println("Auto arrêtée de clignoter.");
    }
    
    public void status(Auto A2) {
        System.out.println("\n=== État de l'auto " + this.getId() + " ===\n");
        System.out.println("L'auto est placée : " + this.estPlacee());
        System.out.println("Auto occupée :" + this.estOccupee());
        if(this.estOccupee()){
            System.out.println("Auto occupée par : " + this.getNomOccupant());
        }
        System.out.println("L'auto est allumée : " + this.estAllumee());
        System.out.println("L'auto est clignotante : " + this.estClignotante());
        System.out.println(this.toString());
        System.out.println("Collision avec A" + A2.getId() + " : "+this.collision(A2));
        System.out.println("\n======================\n");
    }

    /*
    public static void main(String[] args) { //param obligatoire pour le main
        Auto a1 = new Auto();
        Auto a2 = new Auto(10.0f,5.0f);
        a1.status();
        a2.status();
    }
    */
}
