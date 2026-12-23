#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    // Palabra inicial y posición (empezando en 1) de la contraseña dentro de la palabra final
    string palabra = "kpscdgjf";
    int inicio_contrasena = 1449;
    int longitud_contrasena = 16;

    // Se construye la palabra hasta tener los caracteres necesarios para la contraseña
    int paso = 1;
    while (palabra.length() < inicio_contrasena - 1 + longitud_contrasena) {
        // En el paso k se toman k caracteres desde la posición k-1,
        // se invierten y se añaden al final
        string subcadena = palabra.substr(paso - 1, paso);
        reverse(subcadena.begin(), subcadena.end());
        palabra += subcadena;
        paso++;
    }

    // La contraseña son los 16 caracteres que empiezan en la posición 1449
    string contrasena = palabra.substr(inicio_contrasena - 1, longitud_contrasena);
    cout << "La contrasena es: " << contrasena << endl;

    return 0;
}
