#include <iostream>

using namespace std;

// Función recursiva sin condición de parada para simular una maratón de estudio
void resolverEjercicio(long long numeroEjercicio) {
    
    // Aumentamos el tamaño de las variables locales con un arreglo grande
    long long memoriaMental[10000];
    
    // Guardamos el dato para que la compu de verdad reserve el espacio
    memoriaMental[0] = numeroEjercicio;

    // Calculamos el indicador de uso de memoria multiplicando el tamaño
    long long memoriaUsada = numeroEjercicio * 10000 * 8;
    
    // Medimos la profundidad máxima imprimiendo el número de llamada
    cout << "Resolviendo ejercicio " << numeroEjercicio << " | Memoria aprox usada " << memoriaUsada << " bytes\n";

    // Provocamos la saturación llamando a la función infinitamente
    resolverEjercicio(numeroEjercicio + 1);
}

int main() {
    cout << "Iniciando maraton de Ecuaciones Diferenciales...\n";
    
    resolverEjercicio(1);
    
    return 0;
}