#include <iostream>
#include <string>

using namespace std;

// Devuelve la letra en la posición 'indice' (empezando en 0) de la palabra infinita,
// sin construirla: se calcula de qué letra anterior proviene
char obtener_letra(long long indice, const string& semilla) {
    long long longitud_semilla = semilla.length();

    // Caso base: la posición cae dentro de la semilla inicial
    if (indice < longitud_semilla) {
        return semilla[indice];
    }

    // Se busca en qué paso se añadió esa posición:
    // el paso k añade k caracteres al final
    long long longitud_actual = longitud_semilla;
    long long paso = 1;

    while (longitud_actual + paso <= indice) {
        longitud_actual += paso;
        paso++;
    }

    // Posición dentro del bloque añadido en ese paso
    long long desplazamiento = indice - longitud_actual;

    // El bloque es una copia invertida de k caracteres (k = paso) desde la posición k-1,
    // así que la letra viene de la posición simétrica dentro de esa copia
    long long indice_anterior = (paso - 1) + (paso - 1 - desplazamiento);

    return obtener_letra(indice_anterior, semilla);
}

int main() {
    string semilla = "kpscdgjf";

    // La contraseña empieza ahora mucho más lejos (posición 1449 + 10^14)
    long long inicio_contrasena = 1449LL + 100000000000000LL;
    int longitud_contrasena = 16;

    string contrasena = "";
    for (int i = 0; i < longitud_contrasena; i++) {
        contrasena += obtener_letra(inicio_contrasena - 1 + i, semilla);
    }

    cout << "La nueva contrasena es: " << contrasena << endl;

    return 0;
}
