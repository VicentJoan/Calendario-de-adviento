#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    string palabra = "kpscdgjf";
    int inicio_contrasena = 1449;
    int longitud_contrasena = 16;

    int paso = 1;
    while (palabra.length() < inicio_contrasena - 1 + longitud_contrasena) {
        string subcadena = palabra.substr(paso - 1, paso);
        reverse(subcadena.begin(), subcadena.end());
        palabra += subcadena;
        paso++;
    }

    string contrasena = palabra.substr(inicio_contrasena - 1, longitud_contrasena);
    cout << "La contrasena es: " << contrasena << endl;

    return 0;
}

