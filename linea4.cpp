#include <iostream>
#include <chrono>  
#include <vector>

const int MILLONES_DE_OPERACIONES = 10;
const int TOTAL_PAQUETES = MILLONES_DE_OPERACIONES * 1000000;

// Estructura de un "paquete" simple para guardar
struct PaquetePostal {
    int idContenido; // Un entero para darle un peso
};

//Funcion para simular el mostrador de recepcion rapida (Stack)
void procesarEnMostradorStack() {
    //Esto es como poner el paquete directo en el mostrador.
    //Se reserva y libera inmediatamente cuando termina la funcion.
    volatile PaquetePostal p; 
    p.idContenido = 123;
}

int main() {
    std::cout << "=== RENDIMIENTO: STACK VS HEAP ===\n";
    std::cout << "Operaciones: " << MILLONES_DE_OPERACIONES << " millones por prueba.\n\n";

    //Prueba 1:STACK (Mostrador Rapido)
    auto inicioStack = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < TOTAL_PAQUETES; ++i) {
        procesarEnMostradorStack();
    }

    auto finStack = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> tiempoStack = finStack - inicioStack;

    std::cout << "[STACK - Mostrador Postal]\n";
    std::cout << "  - Operaciones: " << TOTAL_PAQUETES << "\n";
    std::cout << "  - Tiempo total: " << tiempoStack.count() << " ms\n";
    std::cout << "  - Tiempo promedio por operacion: " << (tiempoStack.count() / TOTAL_PAQUETES) * 1000 << " ns (nanosegundos)\n\n";


    //Prueba 2: HEAP (Gran Almacen con Administracion)
    //Usamos un vector de punteros para simular el libro central de registros
    //Para asegurarnos de que la memoria se reserva de verdad en el Heap.
    std::vector<PaquetePostal*> libroRegistrosHeap(TOTAL_PAQUETES);

    auto inicioHeap = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < TOTAL_PAQUETES; ++i) {
        // 'new'  llama para buscar espacio
        libroRegistrosHeap[i] = new PaquetePostal();
        libroRegistrosHeap[i]->idContenido = 456; //Guarda el contenido
    }

    auto finHeap = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> tiempoHeap = finHeap - inicioHeap;

    std::cout << "[HEAP - Almacen Central con Registro]\n";
    std::cout << "  - Operaciones: " << TOTAL_PAQUETES << "\n";
    std::cout << "  - Tiempo total: " << tiempoHeap.count() << " ms\n";
    std::cout << "  - Tiempo promedio por operacion: " << (tiempoHeap.count() / TOTAL_PAQUETES) * 1000 << " ns (nanosegundos)\n\n";

   
    std::cout << "=== ANALISIS DE DATOS OBSTENIDOS ===\n";
    double relacionTiempos = tiempoHeap.count() / tiempoStack.count();
    std::cout << "El Heap es aproximadamente " << relacionTiempos << " veces mas lento que el Stack.\n\n";


    //Limpieza obligatoria (evitando una fuga como en la Linea No. 3 de memory leak)
    std::cout << "[LIMPIEZA] Devolviendo todos los paquetes del almacen Heap...\n";
    auto inicioLimpieza = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < TOTAL_PAQUETES; ++i) {
        // 'delete' es el costo administrativo de retirar un paquete
        delete libroRegistrosHeap[i];
    }
    auto finLimpieza = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> tiempoLimpieza = finLimpieza - inicioLimpieza;
    std::cout << "[LIMPIEZA - Heap] Tiempo de limpieza: " << tiempoLimpieza.count() << " ms\n";

    std::cout << "\nExperimento finalizado.\n";

    return 0;
}