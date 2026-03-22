#include <iostream>
#include <chrono>
#include <vector>

using namespace std;
using namespace std::chrono;

// se usa un tamano que sea pesado pero no rompa el programa inmediatamente.
struct GranEstructura {
    double datos[20000]; // Aprox 160 KB
};

// PASO POR VALOR
// Cada vez que se llama, el Stack debe copiar esos 160 KB.
void funcionPorValor(GranEstructura copia) {
    if (copia.datos[0] > 0) return; 
}

//PASO POR REFERENCIA
// No hay copia. Solo se pasa a la "direccion" (8 bytes).
void funcionPorReferencia(const GranEstructura &referencia) {
    if (referencia.datos[0] > 0) return;
}

int main() {
    // se crea el objeto en el HEAP 
    GranEstructura* miDato = new GranEstructura();
    miDato->datos[0] = 1.23;

    cout << "Indicador: Tamano del Objeto: " << sizeof(GranEstructura) / 1024 << " KB" << endl;
    cout << "---------------------------------------------------" << endl;

    const int vueltas = 10000;

    //MEDICION POR VALOR 
    auto inicioV = high_resolution_clock::now();
    for(int i = 0; i < vueltas; i++) {
        funcionPorValor(*miDato); 
    }
    auto finV = high_resolution_clock::now();
    auto tiempoV = duration_cast<milliseconds>(finV - inicioV).count();

    //MEDICION POR REFERENCIA
    auto inicioR = high_resolution_clock::now();
    for(int i = 0; i < vueltas; i++) {
        funcionPorReferencia(*miDato);
    }
    auto finR = high_resolution_clock::now();
    auto tiempoR = duration_cast<milliseconds>(finR - inicioR).count();

    cout << "INDICADORES DE RENDIMIENTO (" << vueltas << " llamadas):" << endl;
    cout << "1. Tiempo (Por Valor):      " << tiempoV << " ms " << endl;
    cout << "2. Tiempo (Por Referencia): " << tiempoR << " ms " << endl;
    cout << "\nINDICADORES DE MEMORIA (Stack):" << endl;
    cout << "- Uso en cada llamada (Valor): ~" << sizeof(GranEstructura) << " bytes" << endl;
    cout << "- Uso en cada llamada (Ref):   ~" << sizeof(&miDato) << " bytes (Solo el puntero)" << endl;

    delete miDato; 
    return 0;
}