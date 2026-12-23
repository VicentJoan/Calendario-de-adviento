#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Cuenta los cuadrados (con cualquier rotación) cuyos 4 vértices son árboles '#'
long long contarCuadradosTotales(const vector<string>& mapa) {
    int filas = mapa.size();
    if (filas == 0) return 0;
    int cols = mapa[0].size();

    // Lista con las coordenadas de todos los árboles
    vector<pair<int, int>> arboles;
    for (int r = 0; r < filas; r++) {
        for (int c = 0; c < cols; c++) {
            if (mapa[r][c] == '#') {
                arboles.push_back({r, c});
            }
        }
    }

    long long conteo_lados = 0;
    int n = arboles.size();

    // Cada pareja ordenada (i, j) se toma como un lado del cuadrado
    for (int i = 0; i < n; i++) {
        int r1 = arboles[i].first;
        int c1 = arboles[i].second;

        for (int j = 0; j < n; j++) {
            if (i == j) continue;

            int r2 = arboles[j].first;
            int c2 = arboles[j].second;

            int dr = r2 - r1;
            int dc = c2 - c1;

            // Los otros dos vértices salen de girar el lado 90 grados
            int r3 = r2 - dc;
            int c3 = c2 + dr;
            int r4 = r1 - dc;
            int c4 = c1 + dr;

            // Deben estar dentro del mapa y ser árboles
            if (r3 >= 0 && r3 < filas && c3 >= 0 && c3 < cols &&
                r4 >= 0 && r4 < filas && c4 >= 0 && c4 < cols) {
                if (mapa[r3][c3] == '#' && mapa[r4][c4] == '#') {
                    conteo_lados++;
                }
            }
        }
    }

    // Cada cuadrado se cuenta 4 veces (una por cada lado orientado en este sentido)
    return conteo_lados / 4;
}

int main() {
    // Prueba con un mapa 7x7 lleno de árboles
    vector<string> test7x7(7, "#######");
    cout << "Test 7x7 (debe dar 196): " << contarCuadradosTotales(test7x7) << endl;

    ifstream archivo("Square.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir Square.txt." << endl;
        return 1;
    }

    // Se leen las líneas ignorando '\r' (ficheros de Windows) y líneas vacías
    vector<string> mapa;
    string linea;
    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (!linea.empty()) {
            mapa.push_back(linea);
        }
    }
    archivo.close();

    cout << "Dimensiones del mapa: " << mapa.size() << "x" << (mapa.empty() ? 0 : mapa[0].size()) << endl;
    cout << "Total de cuadrados con rotacion (Parte 2): " << contarCuadradosTotales(mapa) << endl;

    return 0;
}
