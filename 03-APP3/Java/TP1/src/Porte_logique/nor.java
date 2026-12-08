package Porte_logique;

public class nor extends gate {
    public nor() {
        super() ;
    }
    public nor(boolean a, boolean b, int MAX_ITER) {
        super(a, b, MAX_ITER) ;
    }
    @Override
    public boolean calculResult() {
        return !(a || b) ;
    }

}
