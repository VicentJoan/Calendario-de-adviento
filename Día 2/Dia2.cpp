#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int obtenerIndiceColor(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return -1;
    }
}

int main() {
    ifstream archivo("Text.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir input.txt." << endl;
        return 1;
    }

    string programa;
    
    string linea;
    while (archivo >> linea) {
        programa += linea;
    }
    archivo.close();

    
    int posicion_actual = 0;
    long long distancia_total = 0;

    for (char instruccion : programa) {
        int destino = obtenerIndiceColor(instruccion);
        if (destino == -1) continue;

       
        int pasos = (destino - posicion_actual + 6) % 6;
        if (pasos == 0) {
            pasos = 6; 
        }

        distancia_total += pasos;
        posicion_actual = destino;
    }

    cout << "Instrucciones leidas: " << programa.length() << endl;
    cout << "Distancia total (Parte 1): " << distancia_total << endl;

    return 0;
}