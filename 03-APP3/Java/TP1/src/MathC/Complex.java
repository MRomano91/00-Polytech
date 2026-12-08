package MathC;

public class Complex {
    private final double real;
    private final double imag;
    //final sur methode = la methode ne peut pas etre redéfinie dans une classe fille
    //final sur classe = la classe ne peut pas etre héritée
    public Complex(double real, double imag) {
        this.real = real;
        this.imag = imag;
    }
    public double getReal() {
        return real;
    }
    public double getImag() {
        return imag;
    }
    public Complex(Complex c) {
        this.real = c.getReal();
        this.imag = c.getImag();
    }
    public double module() {
        return Math.sqrt(real * real + imag * imag);
    }
    public double argument() {
        return Math.acos(real/this.module());
    }
    public Complex add(Complex other) {
        return new Complex(this.real + other.real, this.imag + other.imag);
    }
    public Complex produit(Complex other) {
        double realPart = this.real * other.real - this.imag * other.imag;
        double imagPart = this.real * other.imag + this.imag * other.real;
        return new Complex(realPart, imagPart);
    }
    
    @Override
    public String toString() {
        return String.format("%f + %fi", real, imag);
    }
    @Override
    public boolean equals(Object obj) {
        if (this == obj) return true;
        if (obj == null || getClass() != obj.getClass()) return false;
        Complex complex = (Complex) obj;
        return Double.compare(complex.real, real) == 0 &&
               Double.compare(complex.imag, imag) == 0;
    }
}
