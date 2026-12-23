#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Devuelve el período mínimo L tal que la cadena s se puede completar
// repitiendo un patrón de longitud L ('?' = carácter comodín)
int periodoMinimo(const string& s) {
    int n = s.size();
    for (int L = 1; L <= n; L++) {
        bool valido = true;
        // Las posiciones k, k+L, k+2L, ... deben tener todas el mismo color
        for (int k = 0; k < L; k++) {
            char color_fijo = '?';
            for (int i = k; i < n; i += L) {
                if (s[i] != '?') {
                    if (color_fijo == '?') {
                        color_fijo = s[i];
                    } else if (s[i] != color_fijo) {
                        valido = false;
                        break;
                    }
                }
            }
            if (!valido) break;
        }
        if (valido) return L;
    }
    return n;
}

int main() {
    // Prueba con el ejemplo del enunciado
    string ejemplo = "rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r";
    cout << "Test ejemplo Parte 2 (debe dar 16): " << periodoMinimo(ejemplo) << endl;

    ifstream archivo("4.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir 4.txt." << endl;
        return 1;
    }

    // Se juntan todos los trozos del fichero en un único código
    string codigo_gigante;
    string trozo;
    while (archivo >> trozo) {
        codigo_gigante += trozo;
    }
    archivo.close();

    cout << "Longitud total del codigo gigante: " << codigo_gigante.size() << endl;
    cout << "Minimo de instrucciones (Parte 2): " << periodoMinimo(codigo_gigante) << endl;

    return 0;
}
