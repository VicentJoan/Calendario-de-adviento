#include <iostream>
#include <fstream>
#include <string>
#include <vector>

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
    // Prueba con los ejemplos del enunciado: la suma de períodos debe ser 16
    vector<string> ejemplos = {"rgbrgbrgbr", "?rv", "o??v???y", "??bg?v??", "??b?????", "???"};
    int suma_ejemplos = 0;
    for (const string& ej : ejemplos) suma_ejemplos += periodoMinimo(ej);
    cout << "Test ejemplos (debe dar 16): " << suma_ejemplos << endl;

    ifstream archivo("4.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir 4.txt." << endl;
        return 1;
    }

    string linea;
    long long total_instrucciones = 0;
    int lineas_leidas = 0;

    // Cada línea es un programa independiente: se suma su período mínimo
    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (!linea.empty()) {
            total_instrucciones += periodoMinimo(linea);
            lineas_leidas++;
        }
    }
    archivo.close();

    cout << "Lineas procesadas: " << lineas_leidas << endl;
    cout << "Total de instrucciones (Parte 1): " << total_instrucciones << endl;

    return 0;
}
