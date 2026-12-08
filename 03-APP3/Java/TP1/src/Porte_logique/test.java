package Porte_logique;

public class test {
    public static void main(String[] args) {

        System.out.println("NOR :   A      B    Result") ;
        gate g1 = new nor(true, true, 100) ;
        System.out.println("NOR : " + g1.a + "   " + g1.b + "  | "  + g1.result) ;
        g1.setA(false) ;
        System.out.println("NOR : " + g1.a + "  " + g1.b + "  | "  + g1.result) ;
        g1.setA(true) ;
        g1.setB(false) ;
        System.out.println("NOR : " + g1.a + "   " + g1.b + " | "  + g1.result) ;
        gate g3 = new nor() ;
        System.out.println("NOR : " + g3.a + "  " + g3.b + " | "  + g3.result) ;

        System.out.println("\n\nNAND :   A      B     Result") ;
        gate g2 = new nand(true, true , 100) ;
        System.out.println("NAND : " + g2.a + "   " + g2.b + "  | "  + g2.result) ;
        g2.setA(false) ;
        System.out.println("NAND : " + g2.a + "  " + g2.b + "  | "  + g2.result) ;
        g2.setA(true) ;
        g2.setB(false) ;
        System.out.println("NAND : " + g2.a + "   " + g2.b + " | "  + g2.result) ;
        gate g4 = new nand() ;
        System.out.println("NAND : " + g4.a + "  " + g4.b + " | "  + g4.result) ;

        System.out.println("\n\nBascule RS :") ;
        basculeRS b1 = new basculeRS() ;
        b1.afficher() ;
    }
}
