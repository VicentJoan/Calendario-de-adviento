#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Punto {
    long long x, y;
};

// Tipos de regla para localizar un objeto:
// FIJO = coordenadas directas, DESPLAZADO = desplazamiento desde otro objeto,
// ENTRE = punto medio entre otros dos objetos
enum TipoRegla {
    FIJO,
    DESPLAZADO,
    ENTRE
};

struct Regla {
    TipoRegla tipo;
    Punto p;      // coordenadas (FIJO) o desplazamiento (DESPLAZADO)
    string ref1;  // objeto de referencia
    string ref2;  // segundo objeto de referencia (solo ENTRE)
};

// Reglas de cada objeto (puede tener varias alternativas)
unordered_map<string, vector<Regla>> reglas;
// Memoización: coordenadas ya calculadas
unordered_map<string, Punto> memo;
// Objetos en proceso de resolución, para detectar dependencias circulares
unordered_set<string> visitando;

// Convierte "x,y" en un Punto
Punto parsearCoordenadas(const string& str) {
    size_t coma = str.find(',');
    long long x = stoll(str.substr(0, coma));
    long long y = stoll(str.substr(coma + 1));
    return {x, y};
}

// Calcula las coordenadas de un objeto; devuelve false si no se pueden determinar
bool resolver(const string& nombre, Punto& resultado) {
    if (memo.count(nombre)) {
        resultado = memo[nombre];
        return true;
    }

    // Si ya se está resolviendo, hay un ciclo: esta ruta no sirve
    if (visitando.count(nombre)) {
        return false;
    }
    visitando.insert(nombre);

    // Se prueban las reglas hasta encontrar una que se pueda resolver
    for (const auto& r : reglas[nombre]) {
        if (r.tipo == FIJO) {
            memo[nombre] = r.p;
            resultado = r.p;
            visitando.erase(nombre);
            return true;
        }
        else if (r.tipo == DESPLAZADO) {
            Punto p1;
            if (resolver(r.ref1, p1)) {
                Punto res = {p1.x + r.p.x, p1.y + r.p.y};
                memo[nombre] = res;
                resultado = res;
                visitando.erase(nombre);
                return true;
            }
        }
        else if (r.tipo == ENTRE) {
            Punto p1, p2;
            if (resolver(r.ref1, p1) && resolver(r.ref2, p2)) {
                Punto res = {(p1.x + p2.x) / 2, (p1.y + p2.y) / 2};
                memo[nombre] = res;
                resultado = res;
                visitando.erase(nombre);
                return true;
            }
        }
    }

    visitando.erase(nombre);
    return false;
}

int main() {
    ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo input.txt" << endl;
        return 1;
    }

    // Lectura de reglas. Formatos de línea:
    //   X is at x,y  |  X is between A and B  |  X is dx,dy from A
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string destino, is_word, tipo_str;
        ss >> destino >> is_word >> tipo_str;

        if (tipo_str == "at") {
            string coords;
            ss >> coords;
            reglas[destino].push_back({FIJO, parsearCoordenadas(coords), "", ""});
        }
        else if (tipo_str == "between") {
            string ref1, and_word, ref2;
            ss >> ref1 >> and_word >> ref2;
            reglas[destino].push_back({ENTRE, {0, 0}, ref1, ref2});
        }
        else {
            string from_word, ref1;
            ss >> from_word >> ref1;
            reglas[destino].push_back({DESPLAZADO, parsearCoordenadas(tipo_str), ref1, ""});
        }
    }
    archivo.close();

    Punto shovel;
    if (resolver("SHOVEL", shovel)) {
        cout << "Las coordenadas de SHOVEL son: " << shovel.x << "," << shovel.y << endl;
    } else {
        cout << "No se pudieron determinar las coordenadas de SHOVEL." << endl;
    }

    return 0;
}
