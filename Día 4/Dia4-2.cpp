#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int periodoMinimo(const string& s) {
    int n = s.size();
    for (int L = 1; L <= n; L++) {
        bool valido = true;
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
   
    string ejemplo = "rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r";
    cout << "Test ejemplo Parte 2 (debe dar 16): " << periodoMinimo(ejemplo) << endl;

    
    ifstream archivo("4.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir Text.txt." << endl;
        return 1;
    }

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