package com.feteforraine;

public class Piste {
    private Auto[] autos;
    public Piste(int n) {
        autos = new Auto[n];
    }

    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < autos.length; i++) {
            sb.append("Auto ").append(i).append(": ").append(autos[i].toString()).append("\n");
        }
        return sb.toString();
    }
}
