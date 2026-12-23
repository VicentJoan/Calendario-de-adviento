#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <cmath>

using namespace std;

// Posición (fila, columna) de una luz dentro de la cuadrícula del grafo
struct Punto {
    int r, c;
};

// BFS desde un nodo: devuelve la distancia (en enlaces) a cada nodo alcanzable
unordered_map<int, int> bfs(int inicio, const unordered_map<int, unordered_set<int>>& grafo) {
    unordered_map<int, int> dist;
    queue<int> cola;
    dist[inicio] = 0;
    cola.push(inicio);

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();
        for (int vecino : grafo.at(actual)) {
            if (!dist.count(vecino)) {
                dist[vecino] = dist[actual] + 1;
                cola.push(vecino);
            }
        }
    }
    return dist;
}

int main() {
    ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        cerr << "Error al abrir input.txt\n";
        return 1;
    }

    // Grafo no dirigido como lista de adyacencia
    unordered_map<int, unordered_set<int>> grafo;
    string linea;

    // Cada línea tiene el formato "[...]u-v1,v2,...": se ignora lo que hay antes de ']'
    while (getline(archivo, linea)) {
        size_t corchete = linea.find(']');
        if (corchete != string::npos) {
            linea = linea.substr(corchete + 1);
        }

        size_t pos_guion = linea.find('-');
        if (pos_guion == string::npos) continue;

        int u = stoi(linea.substr(0, pos_guion));
        stringstream ss(linea.substr(pos_guion + 1));
        string token;
        while (getline(ss, token, ',')) {
            if (!token.empty()) {
                int v = stoi(token);
                grafo[u].insert(v);
                grafo[v].insert(u);
            }
        }
    }
    archivo.close();

    // Lado de la cuadrícula cuadrada y esquinas (nodos con solo 2 enlaces)
    int lado = static_cast<int>(round(sqrt(grafo.size())));
    vector<int> esquinas;
    for (const auto& [nodo, vecinos] : grafo) {
        if (vecinos.size() == 2) {
            esquinas.push_back(nodo);
        }
    }

    // Se toma una esquina e0 y otra e1 adyacente a ella en el borde
    // (a distancia lado-1 de e0, en lugar de la esquina opuesta)
    int e0 = esquinas[0];
    auto dist0 = bfs(e0, grafo);

    int e1 = -1;
    for (size_t i = 1; i < esquinas.size(); ++i) {
        if (dist0[esquinas[i]] == lado - 1) {
            e1 = esquinas[i];
            break;
        }
    }
    auto dist1 = bfs(e1, grafo);

    // Posición local (fila, columna) de cada luz a partir de sus distancias a e0 y e1
    unordered_map<int, Punto> pos_local;
    for (const auto& [u, _] : grafo) {
        int r = (dist0[u] + dist1[u] - (lado - 1)) / 2;
        int c = dist0[u] - r;
        pos_local[u] = {r, c};
    }

    // Posiciones locales de las luces 1, 2 y 3
    double r1 = pos_local[1].r, c1 = pos_local[1].c;
    double r2 = pos_local[2].r, c2 = pos_local[2].c;
    double r3 = pos_local[3].r, c3 = pos_local[3].c;

    // Coordenadas reales conocidas de esas tres luces
    double X1 = 47, Y1 = 30;
    double X2 = 29, Y2 = 59;
    double X3 = 56, Y3 = 35;

    // Transformación X = a*r + b*c + x0, Y = d*r + e*c + y0,
    // resolviendo el sistema de ecuaciones con las 3 luces conocidas
    double dr2 = r2 - r1, dc2 = c2 - c1;
    double dr3 = r3 - r1, dc3 = c3 - c1;
    double det = dr2 * dc3 - dr3 * dc2;

    if (abs(det) < 1e-9) {
        cerr << "Error: Los puntos 1, 2 y 3 son colineales.\n";
        return 1;
    }

    double dX2 = X2 - X1, dX3 = X3 - X1;
    double a = (dX2 * dc3 - dX3 * dc2) / det;
    double b = (dr2 * dX3 - dr3 * dX2) / det;
    double x0 = X1 - a * r1 - b * c1;

    double dY2 = Y2 - Y1, dY3 = Y3 - Y1;
    double d = (dY2 * dc3 - dY3 * dc2) / det;
    double e = (dr2 * dY3 - dr3 * dY2) / det;
    double y0 = Y1 - d * r1 - e * c1;

    // Se aplica la transformación a la luz 2026
    int r2026 = pos_local[2026].r;
    int c2026 = pos_local[2026].c;

    long long X_final = llround(a * r2026 + b * c2026 + x0);
    long long Y_final = llround(d * r2026 + e * c2026 + y0);

    cout << "Coordenadas de la luz 2026: " << X_final << "," << Y_final << "\n";

    return 0;
}
