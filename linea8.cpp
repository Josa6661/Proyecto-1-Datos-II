#include <iostream>

using namespace std;

// Variables globales accesibles desde cualquier parte
int recordMundial = 9999; // al tener valor inicializado, se ubica en la sección .data
int jugadoresTotales; // sin valor inicializado, se ubica en la sección .bss

void jugarArcade() {
    // Variable estatica que recuerda su valor entre cada partida
    static int monedasInsertadas = 0;
    monedasInsertadas++;
    
    // Variable local que nace y muere en cada ciclo
    int puntosNivel = 100;

    cout << "  [Partida en curso]\n";
    cout << "  Puntos de esta ronda (Local): " << puntosNivel << " | Direccion fisica: " << &puntosNivel << "\n";
    cout << "  Monedas tragadas (Estatica): " << monedasInsertadas << " | Direccion fisica: " << &monedasInsertadas << "\n\n";
}

int main() {
    cout << "=== Maquina Arcade ===\n\n";

    cout << "Revisando donde guarda el sistema las variables globales:\n";
    cout << "-> Record Mundial (.data): " << &recordMundial << "\n";
    cout << "-> Jugadores Totales (.bss): " << &jugadoresTotales << "\n\n";

    cout << "--- Insertando primera moneda ---\n";
    jugarArcade();

    cout << "--- Insertando segunda moneda ---\n";
    jugarArcade();

    cout << "--- Insertando tercera moneda ---\n";
    jugarArcade();

    // Demostracion del peligro del acoplamiento
    jugadoresTotales = 500;
    cout << "--- Acoplamiento ---\n";
    cout << "Se cambiaron los jugadores totales a " << jugadoresTotales << " directamente desde el main.\n";


    return 0; 
}