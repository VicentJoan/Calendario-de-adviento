#include <iostream>
#include <string>

using namespace std;

char obtener_letra(long long indice, const string& semilla) {
    long long longitud_semilla = semilla.length();
    if (indice < longitud_semilla) {
        return semilla[indice];
    }

    long long longitud_actual = longitud_semilla;
    long long paso = 1;

    while (longitud_actual + paso <= indice) {
        longitud_actual += paso;
        paso++;
    }

    long long desplazamiento = indice - longitud_actual;
    long long indice_anterior = (paso - 1) + (paso - 1 - desplazamiento);

    return obtener_letra(indice_anterior, semilla);
}

int main() {
    string semilla = "kpscdgjf";
    long long inicio_contrasena = 1449LL + 100000000000000LL;
    int longitud_contrasena = 16;

    string contrasena = "";
    for (int i = 0; i < longitud_contrasena; i++) {
        contrasena += obtener_letra(inicio_contrasena - 1 + i, semilla);
    }

    cout << "La nueva contrasena es: " << contrasena << endl;

    return 0;
}

