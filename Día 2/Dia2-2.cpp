#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <array>
#include <algorithm>

using namespace std;

// Devuelve el índice (0-5) de cada color, o -1 si el carácter no es un color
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

// Estado de la memoización: posición actual y cuántos colores quedan de cada tipo
struct Estado {
    int pos;
    array<int, 6> rem;
    bool operator<(const Estado& o) const {
        if (pos != o.pos) return pos < o.pos;
        return rem < o.rem;
    }
};

map<Estado, int> memo;

// Distancia máxima que se puede recorrer desde pos usando los colores restantes (rem)
int resolverMax(int pos, array<int, 6>& rem) {
    // Caso base: no queda ningún color por usar
    bool vacio = true;
    for (int x : rem) if (x > 0) vacio = false;
    if (vacio) return 0;

    Estado st{pos, rem};
    auto it = memo.find(st);
    if (it != memo.end()) return it->second;

    int mejor = 0;

    if (rem[pos] > 0) {
        // Si queda el color actual, se usa y se suma una vuelta completa (6)
        rem[pos]--;
        mejor = 6 + resolverMax(pos, rem);
        rem[pos]++;
    } else {
        // Si no, se prueba avanzar de 1 a 5 posiciones hasta un color disponible
        for (int dist = 1; dist <= 5; dist++) {
            int sig = (pos + dist) % 6;
            if (rem[sig] > 0) {
                rem[sig]--;
                mejor = max(mejor, dist + resolverMax(sig, rem));
                rem[sig]++;
            }
        }
    }

    return memo[st] = mejor;
}

int main() {
    ifstream archivo("Text.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir Text.txt." << endl;
        return 1;
    }

    // Cuenta cuántos colores hay disponibles de cada tipo
    array<int, 6> disponibles = {0, 0, 0, 0, 0, 0};
    string linea;
    while (archivo >> linea) {
        for (char c : linea) {
            int idx = obtenerIndiceColor(c);
            if (idx != -1) disponibles[idx]++;
        }
    }
    archivo.close();

    cout << "Distancia maxima real (Parte 2): " << resolverMax(0, disponibles) << endl;
    return 0;
}
