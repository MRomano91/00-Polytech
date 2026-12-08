package TabGestion;

public class tab {
    
    static int[] tabInt (String[] strings) {
        int[] tab = new int[strings.length];
        for (int i = 0; i < strings.length; i++) {
            tab[i] = Integer.parseInt(strings[i]);
        }
        return tab;
    }
    static void afficheTab(int[] tab) {
        StringBuilder out = new StringBuilder();
        out.append("[");
        for (int i = 0; i < tab.length; i++) {
            out.append(tab[i]);
            if (i < tab.length - 1) {
                out.append(", ");
            }
        }
        out.append("]");
        System.out.println(out);
    }
    static int maxTab(int[] tab) {
        int max = Integer.MIN_VALUE;
        for (int i : tab) {
            if (i > max) {
                max = i;
            }
        }
        return max;
    }
    static int IminTab(int[] tab) {
        int min = Integer.MAX_VALUE;
        int indexMin = -1;
        for (int i = 0; i < tab.length; i++) {
            if (i < min) {
                min = tab[i];
                indexMin = i;
            }
        }
        return indexMin;
    }
    static boolean switchMin (int[] tabMin, int[] tabMax) {
        int i = IminTab(tabMin);
        if (i != -1 && i < tabMax.length) {
            tabMin[i] = maxTab(tabMax);
            return  true;
        }
        return false ;
    }
    public static int somme(int... valeurs) {
        int total = 0;
        for (int v : valeurs) {
            total += v;
        }
        return total;
    }
    public static void main(String[] args) {
        int[] tab = tabInt(args);
        afficheTab(tab);
        System.out.println("Max: " + maxTab(tab));
        int[] tabMin = {3, 1, 4};
        System.out.println("Index Min: " + IminTab(tabMin));
        switchMin(tabMin, tab);
        System.out.println("Tab Min après switch: ");
        afficheTab(tabMin);
        System.out.println("Test de la méthode somme: ");
        System.out.println(somme(1, 2, 3));
        System.out.println(somme(10, 20));
        System.out.println(somme()) ;

    } 
}
