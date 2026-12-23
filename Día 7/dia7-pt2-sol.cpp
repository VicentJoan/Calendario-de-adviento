#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cmath>

using namespace std;

int main() {
    ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo input.txt" << endl;
        return 1;
    }

    // Asigna un identificador numérico (0, 1, 2...) a cada objeto, que será su columna
    unordered_map<string, int> id_mapa;
    auto obtener_id = [&](const string& nombre) {
        if (!id_mapa.count(nombre)) {
            int nuevo_id = id_mapa.size();
            id_mapa[nombre] = nuevo_id;
        }
        return id_mapa[nombre];
    };

    // Ecuación lineal: suma(coef * incógnita) = rhs, para las coordenadas x e y a la vez
    struct Ecuacion {
        vector<pair<int, double>> terminos;
        double rhs_x;
        double rhs_y;
    };

    vector<Ecuacion> ecuaciones;
    string linea;

    // Cada línea del input se convierte en una ecuación:
    //   X is at x,y          ->  X = (x,y)
    //   X is between A and B ->  2X - A - B = 0
    //   X is dx,dy from A    ->  X - A = (dx,dy)
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string destino, is_word, tipo_str;
        ss >> destino >> is_word >> tipo_str;

        int id_dest = obtener_id(destino);

        if (tipo_str == "at") {
            string coords;
            ss >> coords;
            size_t coma = coords.find(',');
            double x = stod(coords.substr(0, coma));
            double y = stod(coords.substr(coma + 1));

            ecuaciones.push_back({{{id_dest, 1.0}}, x, y});
        }
        else if (tipo_str == "between") {
            string ref1, and_word, ref2;
            ss >> ref1 >> and_word >> ref2;
            int id1 = obtener_id(ref1);
            int id2 = obtener_id(ref2);

            ecuaciones.push_back({{{id_dest, 2.0}, {id1, -1.0}, {id2, -1.0}}, 0.0, 0.0});
        }
        else {
            string from_word, ref1;
            ss >> from_word >> ref1;
            int id1 = obtener_id(ref1);

            size_t coma = tipo_str.find(',');
            double dx = stod(tipo_str.substr(0, coma));
            double dy = stod(tipo_str.substr(coma + 1));

            ecuaciones.push_back({{{id_dest, 1.0}, {id1, -1.0}}, dx, dy});
        }
    }
    archivo.close();

    int n_vars = id_mapa.size();
    int n_eqs = ecuaciones.size();

    // Matriz ampliada: n_vars columnas de coeficientes + 2 columnas (rhs de x y de y)
    vector<vector<double>> mat(n_eqs, vector<double>(n_vars + 2, 0.0));
    for (int i = 0; i < n_eqs; ++i) {
        for (auto& t : ecuaciones[i].terminos) {
            mat[i][t.first] += t.second;
        }
        mat[i][n_vars] = ecuaciones[i].rhs_x;
        mat[i][n_vars + 1] = ecuaciones[i].rhs_y;
    }

    // Eliminación de Gauss-Jordan con pivote parcial
    int fila_pivote = 0;
    vector<int> col_pivote(n_vars, -1);  // fila donde cada columna tiene su pivote

    for (int col = 0; col < n_vars && fila_pivote < n_eqs; ++col) {
        // Se elige como pivote la fila con mayor valor absoluto (más estable numéricamente)
        int sel = fila_pivote;
        for (int i = fila_pivote + 1; i < n_eqs; ++i) {
            if (abs(mat[i][col]) > abs(mat[sel][col])) {
                sel = i;
            }
        }

        // Columna sin pivote: la incógnita queda libre
        if (abs(mat[sel][col]) < 1e-9) continue;

        swap(mat[fila_pivote], mat[sel]);
        col_pivote[col] = fila_pivote;

        // Se normaliza la fila para que el pivote valga 1
        double div = mat[fila_pivote][col];
        for (int j = col; j <= n_vars + 1; ++j) {
            mat[fila_pivote][j] /= div;
        }

        // Se elimina esa columna en todas las demás filas
        for (int i = 0; i < n_eqs; ++i) {
            if (i != fila_pivote && abs(mat[i][col]) > 1e-9) {
                double factor = mat[i][col];
                for (int j = col; j <= n_vars + 1; ++j) {
                    mat[i][j] -= factor * mat[fila_pivote][j];
                }
            }
        }
        fila_pivote++;
    }

    // X tiene solución única si tiene pivote y su fila no depende de incógnitas libres
    if (id_mapa.count("X")) {
        int id_x = id_mapa["X"];
        int r = col_pivote[id_x];
        if (r != -1) {
            bool unica = true;
            for (int c = id_x + 1; c < n_vars; ++c) {
                if (abs(mat[r][c]) > 1e-9) {
                    unica = false;
                    break;
                }
            }
            if (unica) {
                long long res_x = llround(mat[r][n_vars]);
                long long res_y = llround(mat[r][n_vars + 1]);
                cout << "Las coordenadas de X son: " << res_x << "," << res_y << endl;
                return 0;
            }
        }
    }

    cout << "No se pudieron determinar las coordenadas de X." << endl;
    return 0;
}
