#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

// Aplica un botón al número x y devuelve el nuevo valor.
// Si el resultado no cabe en 4 dígitos (> 9999), el botón no tiene efecto.
long long aplicarBoton(long long x, const string& btn) {
    // Se quitan los corchetes: "[*9]" -> "*9"
    string op = btn;
    if (!op.empty() && op.front() == '[') op.erase(0, 1);
    if (!op.empty() && op.back() == ']') op.pop_back();

    long long resultado = x;

    if (op == "bksp") {
        // Borra el último dígito
        resultado = x / 10;
    } else if (op == "oct") {
        // Convierte x a octal y lo lee como número decimal
        if (x == 0) return 0;
        string oct_str = "";
        long long temp = x;
        while (temp > 0) {
            oct_str = char('0' + (temp % 8)) + oct_str;
            temp /= 8;
        }
        if (oct_str.size() > 4) return x;
        resultado = stoll(oct_str);
    } else if (!op.empty() && op[0] == '*') {
        // Multiplicar por a
        long long a = stoll(op.substr(1));
        resultado = x * a;
    } else if (!op.empty() && op[0] == '/') {
        // División entera entre a
        long long a = stoll(op.substr(1));
        resultado = x / a;
    } else if (op.find("->") != string::npos) {
        // Sustituye cada dígito a por el dígito b
        size_t flecha = op.find("->");
        char a = op[0];
        char b = op[flecha + 2];
        string s = to_string(x);
        for (char& c : s) {
            if (c == a) c = b;
        }
        resultado = stoll(s);
    } else {
        // Botón de dígito: se añade al final del número (máximo 4 dígitos)
        string nuevo = (x == 0) ? op : (to_string(x) + op);
        if (nuevo.size() > 4) return x;
        resultado = stoll(nuevo);
    }

    if (resultado > 9999) {
        return x;
    }
    return resultado;
}

// BFS desde 0: suma de todos los números alcanzables con los botones dados
long long resolverParte2(const vector<string>& botones) {
    vector<bool> visitado(10000, false);
    queue<int> cola;

    visitado[0] = true;
    cola.push(0);

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        for (const string& btn : botones) {
            int siguiente = static_cast<int>(aplicarBoton(actual, btn));
            if (siguiente >= 0 && siguiente <= 9999 && !visitado[siguiente]) {
                visitado[siguiente] = true;
                cola.push(siguiente);
            }
        }
    }

    long long suma = 0;
    for (int i = 0; i <= 9999; i++) {
        if (visitado[i]) {
            suma += i;
        }
    }
    return suma;
}

int main() {
    // Prueba con el ejemplo del enunciado
    vector<string> ejemplo = {"[9]", "[*9]", "[/2]", "[1->9]", "[oct]", "[bksp]"};
    cout << "Test ejemplo Parte 2 (debe dar 35332647): " << resolverParte2(ejemplo) << endl;

    ifstream archivo("Microondas.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir Microondas.txt." << endl;
        return 1;
    }

    // Cada token del fichero es un botón
    vector<string> botones;
    string token;
    while (archivo >> token) {
        botones.push_back(token);
    }
    archivo.close();

    cout << "Botones leidos: " << botones.size() << endl;
    cout << "Suma total alcanzable (Parte 2): " << resolverParte2(botones) << endl;

    return 0;
}
