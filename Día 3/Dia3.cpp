#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ifstream archivo("Square.txt"); 
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo de entrada." << endl;
        return 1;
    }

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


    for (int r = 0; r < filas; r++) {
        for (int c = 0; c < cols; c++) {
            if (mapa[r][c] != '#') continue;

          
            int max_lado = min(filas - 1 - r, cols - 1 - c);
            for (int d = 1; d <= max_lado; d++) {
               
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