package MathC;

public class ComplexMemoire extends Complex {
    private String Memoire;
    private static String SEPARATEUR = " | ";
    private int indexMemoire = 0;
    private static String[] MemoireCollective; //à remplacer par un tableau dynamique 

    public ComplexMemoire (double real,double imag) {
        super(real, imag);
        this.indexMemoire = this.MemoireCollective.length;
        if (this.indexMemoire == 0) {
            MemoireCollective = new String[1]; //initialisation du tableau à modifier pour le rendre dynamique
        }
        this.Memoire = "Item " + this.indexMemoire + " : ";
        MemoireCollective[indexMemoire] = this.Memoire; //à modifier
    }
    public ComplexMemoire (Complex c) {
        super(c.getReal(), c.getImag());
        this.Memoire = this.toString();
    }
    public String getMemoire() {
        return Memoire;
    }
    private void setMemoire(String... memoire) {
        for (String m : memoire) {
            Memoire = Memoire + m;
        }
        MemoireCollective[indexMemoire] = Memoire;
    }
    private void UpdateMemoire(Complex c , String operation , Complex res) {
        this.setMemoire(this.toString(), operation, c.toString(), " = ", res.toString(), SEPARATEUR);
    }
    public static void afficheMemoir() {
        for (String m : MemoireCollective) {
            System.out.println(m);
        }
    }
    @Override
    public Complex add(Complex c) {
        Complex result = super.add(c);
        UpdateMemoire(c, " + ",result);
        return result;
    }
    @Override
    public Complex produit(Complex c) {
        Complex result = super.produit(c);
        UpdateMemoire(c, " * ",result);
        return result;
    }
}
