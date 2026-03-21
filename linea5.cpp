#include <iostream>

using namespace std;

// Generamos la llave temporal en el Stack
int* generarClaveTemporal() {
    int claveSecreta = 8899;
    int* puntero = &claveSecreta;
    
    cout << "1. Stack Clave temporal en direccion " << puntero << " con valor " << *puntero << "\n";
    
    // Retornar direcciones de variables locales
    return puntero; 
}

// Generamos el pase VIP en el Heap para poder comparar
int* generarPasePermanente() {
    int* paseVIP = new int;
    *paseVIP = 5544;
    
    cout << "2. Heap Pase permanente en direccion " << paseVIP << " con valor " << *paseVIP << "\n";
    
    return paseVIP;
}

// Distractor ajustado para forzar la corrupcion en el Stack sin que el compilador lo borre
void procesoDistractor() {
    // volatile obliga al sistema a escribir la basura en la memoria real
    volatile int trampa[5];
    for (int i = 0; i < 5; i++) {
        trampa[i] = 9999;
    }
}

int main() {
    cout << "=== Comparacion Stack y Heap ===\n\n";

    // Guardamos ambas direcciones
    int* punteroTemporal = generarClaveTemporal();
    int* punteroPermanente = generarPasePermanente();
    
    cout << "\n3. El sistema hace otras cosas y ensucia el Stack...\n";
    
    // El distractor entra a sobreescribir la memoria reciclada del Stack
    cout << "\n4. Lectura repetida del Stack muerto (comportamiento indefinido)\n";
    for (int i = 1; i <= 3; i++) {
        procesoDistractor();
        cout << "Intento " << i << " en Stack " << *punteroTemporal 
             << " (cambio = corrupcion detectada)\n";
    }
    
    cout << "\n5. Lectura repetida del Heap vivo (estable y seguro)\n";
    for (int i = 1; i <= 3; i++) {
        cout << "Intento " << i << " en Heap " << *punteroPermanente 
             << " (siempre igual = seguro)\n";
    }

    // Limpiamos la memoria dinamica
    delete punteroPermanente;

    return 0;
}