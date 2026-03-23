#include <iostream>

using namespace std;

// Experimento A: intercalamos tipos de datos de diferentes tamaños
struct PaqueteRiegoDesordenado {
    char idSensor;      // 1 byte
    double humedad;     // 8 bytes
    bool bombaActiva;   // 1 byte
    int tiempoCarga;    // 4 bytes
}; 

// Experimento B: agrupamos los datos del más grande al más pequeño
struct PaqueteRiegoOrdenado {
    double humedad;     // 8 bytes
    int tiempoCarga;    // 4 bytes
    char idSensor;      // 1 byte
    bool bombaActiva;   // 1 byte
}; 

int main() {
    cout << "=== Experimento Libre: Alineacion de Memoria ===\n\n";

    cout << "Analizando los paquetes de datos para el sistema de riego...\n\n";

    // Mostramos el tamaño real que ocupan en la RAM
    cout << "1. Tamano del paquete DESORDENADO: " << sizeof(PaqueteRiegoDesordenado) << " bytes\n";
    cout << "2. Tamano del paquete ORDENADO: " << sizeof(PaqueteRiegoOrdenado) << " bytes\n\n";

    return 0;
}