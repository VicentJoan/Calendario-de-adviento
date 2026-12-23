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
            // Si el vecino no tiene distancia asignada, aún no se ha visitado
            if (dist.find(vecino) == dist.end()) {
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
        cerr << "Error al abrir input.txt" << endl;
        return 1;
    }

    // Grafo no dirigido como lista de adyacencia
    unordered_map<int, unordered_set<int>> grafo;
    string linea;

    // Cada línea tiene el formato "u-v1,v2,...": se enlaza u con cada v
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        size_t pos_guion = linea.find('-');
        if (pos_guion == string::npos) continue;

        int u = stoi(linea.substr(0, pos_guion));
        stringstream ss(linea.substr(pos_guion + 1));
        string token;

        while (getline(ss, token, ',')) {
            int v = stoi(token);
            grafo[u].insert(v);
            grafo[v].insert(u);
        }
    }
    archivo.close();

    // Las luces forman una cuadrícula cuadrada: lado = raíz del número de luces
    int total_luces = grafo.size();
    int lado = static_cast<int>(round(sqrt(total_luces)));
    cout << "Total de luces: " << total_luces << " (Cuadricula de " << lado << "x" << lado << ")\n";

    // Las esquinas son los nodos con solo 2 enlaces
    vector<int> esquinas;
    for (const auto& [nodo, vecinos] : grafo) {
        if (vecinos.size() == 2) {
            esquinas.push_back(nodo);
        }
    }

    if (esquinas.size() != 4) {
        cerr << "Error: Se esperaban 4 esquinas y se encontraron " << esquinas.size() << ".\n";
        return 1;
    }

    cout << "Esquinas encontradas: ";
    for (int e : esquinas) cout << e << " ";
    cout << "\n";

    // Distancias desde cada esquina a todos los nodos
    vector<unordered_map<int, int>> distancias_por_esquina;
    for (int e : esquinas) {
        distancias_por_esquina.push_back(bfs(e, grafo));
    }

    // El centro es el nodo que está a distancia (lado - 1) de las 4 esquinas
    int objetivo = lado - 1;
    for (const auto& [nodo, _] : grafo) {
        bool es_centro = true;
        for (int e = 0; e < 4; ++e) {
            if (distancias_por_esquina[e][nodo] != objetivo) {
                es_centro = false;
                break;
            }
        }
        if (es_centro) {
            cout << "\n>>> El ID de la luz exactamente en el centro es: " << nodo << " <<<\n";
            return 0;
        }
    }

    cout << "No se encontro el nodo central.\n";
    return 0;
}
