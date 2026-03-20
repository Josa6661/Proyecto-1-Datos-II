#include <iostream>

using namespace std;

void analizarMemoriaCircuito() {
    cout << "--- Midiendo el Stack con componentes basicos ---\n";
    
    // REQUERIMIENTO 1 y 3 Creamos variables locales simples y mostramos su direccion
    int voltajeBase = 5;
    int resistenciaFija = 220;
    int corrienteInicial = 10;
    
    long long dirV = (long long)&voltajeBase;
    long long dirR = (long long)&resistenciaFija;
    long long dirC = (long long)&corrienteInicial;
    
    cout << "Voltaje guardado en " << &voltajeBase << "\n";
    cout << "Resistencia guardada en " << &resistenciaFija << "\n";
    
    // INDICADORES Diferencia entre direcciones consecutivas y orden de crecimiento del Stack
    if (dirR < dirV) {
        cout << "  El Stack bajó. Distancia exacta de " << (dirV - dirR) << " bytes\n";
    } else {
        cout << "  El Stack subió. Distancia exacta de " << (dirR - dirV) << " bytes\n";
    }
    
    cout << "Corriente guardada en " << &corrienteInicial << "\n";
    if (dirC < dirR) {
        cout << "  El Stack bajó. Distancia exacta de " << (dirR - dirC) << " bytes\n";
    } else {
        cout << "  El Stack subió. Distancia exacta de " << (dirC - dirR) << " bytes\n";
    }

    cout << "\n--- Midiendo el Heap con lotes gigantes de capacitores ---\n";
    
    int cantidadLote = 15;
    long long dirAnterior = 0;
    
    // Guardamos los punteros temporalmente para evitar fugas de memoria al final
    int* historialLotes[4]; 
    
    // REQUERIMIENTO 4 Incrementamos el tamano en un bucle para forzar el uso intensivo
    for (int i = 0; i < 4; i++) {
        
        // REQUERIMIENTO 2 Reservamos memoria dinamica progresiva usando new
        historialLotes[i] = new int[cantidadLote];
        long long dirActual = (long long)historialLotes[i];
        
        cout << "Lote " << (i+1) << " pidiendo " << cantidadLote << " unidades. Cayó en " << historialLotes[i] << "\n";
        
        // INDICADORES Orden de crecimiento y diferencias abismales en el Heap
        if (i > 0) {
            if (dirActual > dirAnterior) {
                cout << "  El Heap subió. Salto de " << (dirActual - dirAnterior) << " bytes\n";
            } else {
                cout << "  El Heap bajó. Salto de " << (dirAnterior - dirActual) << " bytes\n";
            }
        }
        
        dirAnterior = dirActual;
        
        // Multiplicamos agresivamente para generar un uso más intensivo
        cantidadLote = cantidadLote * 4; 
    }
    
    cout << "\n--- Recogiendo los componentes de la mesa ---\n";
    for (int i = 0; i < 4; i++) {
        delete[] historialLotes[i];
    }
    cout << "Memoria dinamica liberada correctamente.\n";
}

int main() {
    analizarMemoriaCircuito();
    return 0;
}