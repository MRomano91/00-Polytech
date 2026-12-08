import com.feteforraine.Auto;

public class Test {
    public static void main(String[] args) { 
        Auto a1 = new Auto();
        Auto a2 = new Auto(10.0f,5.0f);
        //a1.status();
        //a2.status();

        Auto a3 = new Auto();

        a3.ajouteOccupant("Alice"); //échoue
        a3.place(10.5f, 20.0f);
        a3.ajouteOccupant("Alice");
        a3.allume();
        a3.demarreClignotement();
        //a3.status();
    }

}
