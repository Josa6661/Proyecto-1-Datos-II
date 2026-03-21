#include <iostream>
#include <thread>
#include <chrono>


// Cada "Paquete" pesará aproximadamente 1 Megabyte (MB).
struct PaqueteOlvidado {
    char contenido[1024 * 1024]; // 1 MB de datos basura
};

int main() {
    std::cout << "=== MEMORY LEAK ===" << std::endl;
    std::cout << "Bodega de correos que recibe paquetes pero nunca los entrega." << std::endl;
    std::cout << "Ver mediante el Administrador de Tareas para ver el consumo de RAM.\n" << std::endl;

    long long memoriaAcumuladaMB = 0;
    int dia = 1;

    //Bucle prolongado (infinito) 
    while (true) {
        //Reservar memoria dinámica SIN liberarla (El origen de la fuga)
        PaqueteOlvidado* nuevoPaquete = new PaqueteOlvidado();

        //Llenamos el paquete con algún dato para asegurar que el SO asigne la memoria real
        nuevoPaquete->contenido[0] = 'X';

        //Medir consumo (Llevamos un registro lógico de cuánto hemos pedido)
        memoriaAcumuladaMB++;

        //Imprimir cómo se va modificando el sistema (Indicadores)
        std::cout << "[Dia " << dia << "] "
            << "Paquete guardado en la direccion del Heap: " << nuevoPaquete
            << " | RAM Acumulada aprox: " << memoriaAcumuladaMB << " MB" << std::endl;

        dia++;


        //Pequeña pausa para ver la degradación y el aumento del Heap lentamente.
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        //sin implementar una condicion diferente, el consumo de memoria se irá incrementando 
        //esos megabytes se quedan ocupados indefinidamente.
    }

    return 0;
}