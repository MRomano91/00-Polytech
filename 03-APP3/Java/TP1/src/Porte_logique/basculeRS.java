package Porte_logique;

public class basculeRS {
    private nor nor1 ;
    private nor nor2 ;
    // boolean S nor1.a ;
    // boolean R nor2.a ;
    // boolean Q nor1.result = nor2.b;
    // boolean Qbar nor2.result = nora.b;

    public basculeRS() {
        this(100) ;
    }
    public basculeRS(int MAX_ITER) {
        this(MAX_ITER, MAX_ITER) ;
    }
    public basculeRS(int MAX_ITER_1, int MAX_ITER_2) {
        nor1 = new nor(false, false, MAX_ITER_1) ;
        nor2 = new nor(false, false, MAX_ITER_2) ;
    }
    public basculeRS(nor n1, nor n2 , int MAX_ITER) {
        nor1 = n1 ;
        nor2 = n2 ;
        nor1.setA(false) ;
        nor1.setB(nor2.getResult()) ;
        nor2.setA(false) ;
        nor2.setB(nor1.getResult()) ;
    }
    public basculeRS(boolean s, boolean r, int MAX_ITER_1, int MAX_ITER_2) {
        nor1 = new nor(s, false, MAX_ITER_1) ;
        nor2 = new nor(r, nor1.getResult(), MAX_ITER_2) ;
    }
    public basculeRS(boolean s, boolean r) {
        this(s, r, 100, 100) ;
    }

    public boolean getS() {
        return nor1.getA() ;
    }
    public boolean getR() {
        return nor2.getA() ;
    }
    public boolean getQ() {
        return nor1.result ;
    }
    public boolean getQbar() {
        return nor2.result ;
    }
    public void setS(boolean s) {
        nor1.setA(s) ;
        nor2.setB(nor1.result) ;
    }
    public void setR(boolean r) {
        nor2.setA(r) ;
        nor1.setB(nor2.result) ;
    }

    public void afficher() {
        System.out.println("S : " + getS() + "  R : " + getR() + "  Q : " + getQ() + "  Qbar : " + getQbar()) ;
        System.out.println("Cycles de la porte 1 : " + nor1.getIter() + "/" + nor1.getMAX_ITER()) ;
        System.out.println("Cycles de la porte 2 : " + nor2.getIter() + "/" + nor2.getMAX_ITER()) ;
    }
}
