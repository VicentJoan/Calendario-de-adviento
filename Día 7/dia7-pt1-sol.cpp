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

enum TipoRegla {
    FIJO,
    DESPLAZADO,
    ENTRE
};

struct Regla {
    TipoRegla tipo;
    Punto p;
    string ref1;
    string ref2;
};

unordered_map<string, vector<Regla>> reglas;
unordered_map<string, Punto> memo;
unordered_set<string> visitando;

Punto parsearCoordenadas(const string& str) {
    size_t coma = str.find(',');
    long long x = stoll(str.substr(0, coma));
    long long y = stoll(str.substr(coma + 1));
    return {x, y};
}

bool resolver(const string& nombre, Punto& resultado) {
    if (memo.count(nombre)) {
        resultado = memo[nombre];
        return true;
    }

    if (visitando.count(nombre)) {
        return false;
    }
    visitando.insert(nombre);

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
