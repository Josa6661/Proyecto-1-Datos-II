#include <iostream>
#include <vector>
#include <chrono>
#include <random>

// Tamaños de "vehiculos" en bytes
const int MOTO = 64;
const int AUTO = 1024;
const int BUS  = 1024 * 512; // 512 KB (Bloque grande)

int main() {
    std::cout << "=== SIMULADOR DE FRAGMENTACION DEL HEAP ===\n";

    std::vector<char*> estacionamiento;
    std::default_random_engine generador;
    std::uniform_int_distribution<int> tipoVehiculo(1, 3);

    //Ejecutar durante un tiempo largo (simulado con miles de iteraciones)
    for (int i = 0; i < 50000; ++i) {
        
        // Decidir qué entra
        int decision = tipoVehiculo(generador);
        size_t tamanoActual = (decision == 1) ? MOTO : (decision == 2) ? AUTO : BUS;

        //se mide la latencia
        auto inicio = std::chrono::high_resolution_clock::now();
        char* nuevoBloque = new(std::nothrow) char[tamanoActual]; 
        auto fin = std::chrono::high_resolution_clock::now();

        if (!nuevoBloque) {
            std::cout << "[!] FALLO DE ASIGNACION en iteracion " << i 
                      << ". El estacionamiento esta muy fragmentado.\n";
            break;
        }

        estacionamiento.push_back(nuevoBloque);

        // Imprimir comportamiento cada 10,000 iteraciones
        if (i % 10000 == 0) {
            std::chrono::duration<double, std::nano> latencia = fin - inicio;
            std::cout << "[Iteracion " << i << "] Direccion asignada: " << (void*)nuevoBloque 
                      << " | Latencia: " << latencia.count() << " ns\n";
        }

        // Simular que algunos vehículos se van de forma aleatoria (Libera memoria salteada)
        if (estacionamiento.size() > 100 && i % 2 == 0) {
            int indiceAleatorio = generador() % estacionamiento.size();
            delete[] estacionamiento[indiceAleatorio];
            estacionamiento.erase(estacionamiento.begin() + indiceAleatorio);
        }
    }

    std::cout << "\nLimpiando estacionamiento final...\n";
    for (char* p : estacionamiento) delete[] p;

    return 0;
}