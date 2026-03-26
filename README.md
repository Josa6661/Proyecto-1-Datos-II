# Proyecto-1-Datos-II

# Análisis de Gestión de Memoria en C++ (Stack, Heap y Optimización)

**Curso:** Algoritmos y Estructuras de Datos II (CE2103)  
**Institución:** Tecnológico de Costa Rica (TEC)  
**Autores:** Camila Navarro Valverde y Josafat Solano Quirós  

## Descripción del Proyecto
Este proyecto es una investigación completamente empírica y práctica sobre cómo el lenguaje C++ gestiona verdaderamente la memoria a bajo nivel. A diferencia de los entornos con recolección de basura automática, aquí tomamos el control total de los punteros para observar las diferencias físicas, los límites de capacidad y el rendimiento entre la memoria local (Stack), la memoria dinámica (Heap) y las secciones estáticas (`.data` y `.bss`). 

A través de simulaciones de estrés, llevamos el hardware al límite para demostrar cómo las decisiones de arquitectura y diseño de código impactan de manera directa en la estabilidad de un sistema.

## Líneas de Investigación (Experimentos)
El código fuente está dividido en 10 simulaciones principales:

1. **Geografía de la memoria:** Mapeo de direcciones físicas para comprobar que el Stack crece hacia abajo y el Heap hacia arriba.
2. **Límites del Stack:** Algoritmo recursivo infinito que provoca un colapso abrupto por *Stack Overflow* al alcanzar los 2 MB de memoria.
3. **Peligro del Heap:** Fuga de memoria dinámica (*Memory Leak*) no controlada que secuestra progresivamente los recursos hasta asfixiar al sistema operativo.
4. **Prueba de rendimiento:** Comparativa de latencia ejecutando 10 millones de operaciones, demostrando que el Stack es casi 20 veces más rápido que el Heap.
5. **Ciclo de vida y Scope:** Simulación que evidencia la corrupción de datos locales (comportamiento indefinido) frente a la persistencia de la memoria dinámica.
6. **Fragmentación de RAM:** Asignaciones y liberaciones aleatorias que disparan la latencia de la CPU al buscar espacios contiguos en el Heap.
7. **Paso por Valor vs Referencia:** Cuantificación del ahorro masivo de recursos al transferir objetos pesados mediante punteros en lugar de realizar copias en memoria.
8. **Acoplamiento Global:** Ubicación física de variables globales y estáticas, demostrando la vulnerabilidad de dejar datos expuestos a modificaciones externas.
9. **Arreglos Masivos:** Procesamiento de 5 millones de datos que provoca el colapso del Stack pero que es manejado con éxito por el Heap.
10. **Alineación y Padding:** Optimización arquitectónica ordenando las variables de un *struct* para evitar la inyección de "bytes fantasma" por parte del compilador.
