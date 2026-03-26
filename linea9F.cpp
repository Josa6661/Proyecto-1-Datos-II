#include <iostream>
#include <chrono>

using namespace std;
const int tamano_imagen = 5000000;

void procesarEnStack() 
{
    cout << "Creando arreglo de " << tamano_imagen << " datos en el Stack...\n";

    // arreglo grande en Stack
    int pixelesStack[tamano_imagen];

    // Empezamos a medir el tiempo de acceso y escritura
    auto inicio = chrono::high_resolution_clock::now();

    for (int i = 0; i < tamano_imagen; i++)
    {
        pixelesStack[i] = i * 2; // Simulamos procesar la imagen
    }

    auto fin = chrono::high_resolution_clock::now();
    auto duracion = chrono::duration_cast<chrono::microseconds>(fin - inicio).count();

    // tiempo de acceso
    cout << "Exito. Tiempo de llenado en Stack: " << duracion << " microsegundos.\n\n";
}

void procesarEnHeap()
{
    cout << "Creando arreglo de " << tamano_imagen << " datos en el Heap...\n";

    // arreglo grande en Heap
    // usamos new para pedir espacio en la memoria dinamica para aguantar almacenamiento masivo
    int *pixelesHeap = new int[tamano_imagen];

    auto inicio = chrono::high_resolution_clock::now();

    for (int i = 0; i < tamano_imagen; i++)
    {
        pixelesHeap[i] = i * 2;
    }

    auto fin = chrono::high_resolution_clock::now();
    auto duracion = chrono::duration_cast<chrono::microseconds>(fin - inicio).count();

    cout << "Exito. Tiempo de llenado en Heap: " << duracion << " microsegundos.\n\n";

    delete[] pixelesHeap;
}

int main()
{
    cout << "=== Procesamiento de Imagenes Satelitales ===\n\n";
    cout << "Tamano actual de la prueba: " << tamano_imagen << " enteros.\n\n";

    procesarEnHeap();

    procesarEnStack();

    cout << "Prueba finalizada correctamente.\n";

    return 0;
}