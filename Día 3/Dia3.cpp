#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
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

    int filas = mapa.size();
    int cols = filas > 0 ? mapa[0].size() : 0;
    long long total_cuadrados = 0;

    // Cada árbol '#' se toma como esquina superior izquierda de un posible cuadrado
    for (int r = 0; r < filas; r++) {
        for (int c = 0; c < cols; c++) {
            if (mapa[r][c] != '#') continue;

            // Lado máximo posible sin salirse del mapa
            int max_lado = min(filas - 1 - r, cols - 1 - c);
            for (int d = 1; d <= max_lado; d++) {
                // Cuadrado alineado con los ejes: las otras 3 esquinas deben ser árboles
                if (mapa[r][c + d] == '#' &&
                    mapa[r + d][c] == '#' &&
                    mapa[r + d][c + d] == '#') {
                    total_cuadrados++;
                }
            }
        }
    }

    cout << "Dimensiones del mapa: " << filas << "x" << cols << endl;
    cout << "Total de cuadrados (Parte 1): " << total_cuadrados << endl;

    return 0;
}
