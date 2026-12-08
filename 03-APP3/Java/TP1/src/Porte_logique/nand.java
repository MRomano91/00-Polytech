package Porte_logique;

public class nand extends gate {
    public nand() {
        super() ;
    }
    public nand(boolean a, boolean b, int MAX_ITER) {
        super(a, b, MAX_ITER) ;
    }
    @Override
    public boolean calculResult() {
        return !(a && b) ;
    }

}
