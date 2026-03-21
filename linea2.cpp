#include <iostream>

using namespace std;

// Funcion recursiva sin condicion de parada 
void apilarPlato(int numeroDePlato) {
    
    // Aumentamos el tamano con un arreglo gigante para saturar la memoria mas rapido
    long long platoPesado[10000];
    
    // Usamos el arreglo para que el sistema de verdad asigne el espacio
    platoPesado[0] = numeroDePlato;

    // Medimos la profundidad maxima imprimiendo el contador
    cout << "Apilando plato sucio numero " << numeroDePlato << "\n";

    // Provocamos el experimento llamando a la funcion otra vez sin parar
    apilarPlato(numeroDePlato + 1);
}

int main() {
    
    apilarPlato(1);
    
    return 0;
}