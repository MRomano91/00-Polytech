package Porte_logique;

public abstract class gate {
    protected boolean a ;
    protected boolean b ;
    protected boolean result ;
    
    private final int MAX_ITER ;
    private int iter;

    public gate() {
        this(false, false, 100) ;
    }
    public gate(boolean a, boolean b , int MAX_ITER) {
        iter = 4 ;
        this.a = a ;
        this.b = b ;
        result = calculResult() ;
        this.MAX_ITER = MAX_ITER ;
    }
    public boolean getA() {
        iter += 1 ;
        return this.a ;
    }
    public boolean getB() {
        iter += 1 ;
        return this.b ;
    }
    public boolean getResult() {
        iter += 1 ;
        return this.result ;
    }
    public int getMAX_ITER() {
        return this.MAX_ITER ;
    }
    public int getIter() {
        return this.iter ;
    }
    
    public abstract boolean  calculResult();

    public void setA(boolean a) {
        iter += 2 ;
        this.a = a ;
        this.result = calculResult(); // this non nécessaire
    }  
    public void setB(boolean b) {
        iter += 2 ;
        this.b = b ;
        this.result = calculResult(); // this non nécessaire
    }
}
