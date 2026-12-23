#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ifstream archivo("print.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir print.txt." << endl;
        return 1;
    }

    // Cuenta cuántas veces aparece cada número
    unordered_map<long long, int> frecuencias;
    long long numero;
    int total_leidos = 0;

    while (archivo >> numero) {
        frecuencias[numero]++;
        total_leidos++;
    }
    archivo.close();

    // Se pasa a vector para poder ordenar por frecuencia (de menor a mayor)
    vector<pair<long long, int>> lista(frecuencias.begin(), frecuencias.end());

    sort(lista.begin(), lista.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });

    if (lista.size() < 3) {
        cerr << "Error: Hay menos de 3 numeros distintos en el archivo." << endl;
        return 1;
    }

    // Producto de los 3 números menos repetidos
    long long resultado = lista[0].first * lista[1].first * lista[2].first;

    cout << "Total de numeros leidos: " << total_leidos << endl;
    cout << "Top 3 menos repetidos :" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "  #" << (i + 1) << " -> ID: " << lista[i].first
             << " (aparece " << lista[i].second << " veces)" << endl;
    }
    cout << "\nResultado para Advent of Code: " << resultado << endl;

    return 0;
}
