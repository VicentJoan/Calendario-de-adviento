#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>
#include <cstdio>

using namespace std;

// Aplica un botón al número x y devuelve el nuevo valor
long long aplicarBoton(long long x, const string& btn) {
    // Se quitan los corchetes: "[*9]" -> "*9"
    string op = btn;
    if (!op.empty() && op.front() == '[') op.erase(0, 1);
    if (!op.empty() && op.back() == ']') op.pop_back();

    if (op == "bksp") {
        // Borra el último dígito
        return x / 10;
    }
    if (op == "oct") {
        // Convierte x a octal y lo lee como número decimal
        if (x == 0) return 0;
        string oct_str = "";
        long long temp = x;
        while (temp > 0) {
            oct_str = char('0' + (temp % 8)) + oct_str;
            temp /= 8;
        }
        return stoll(oct_str);
    }
    if (!op.empty() && op[0] == '*') {
        // Multiplicar por a
        long long a = stoll(op.substr(1));
        return x * a;
    }
    if (!op.empty() && op[0] == '/') {
        // División entera entre a
        long long a = stoll(op.substr(1));
        return x / a;
    }
    size_t flecha = op.find("->");
    if (flecha != string::npos) {
        // Sustituye cada dígito a por el dígito b
        char a = op[0];
        char b = op[flecha + 2];
        string s = to_string(x);
        for (char& c : s) {
            if (c == a) c = b;
        }
        return stoll(s);
    }

    // Botón de dígito: se añade al final del número
    if (x == 0) return stoll(op);
    return stoll(to_string(x) + op);
}

// Suma de los números alcanzables pulsando como máximo 3 botones
long long resolverParte1(const vector<string>& botones) {
    set<long long> alcanzables;
    alcanzables.insert(0);  // Con 0 pulsaciones se queda en 0

    // Se prueban todas las secuencias de 1, 2 y 3 botones
    for (const string& b1 : botones) {
        long long v1 = aplicarBoton(0, b1);
        alcanzables.insert(v1);

        for (const string& b2 : botones) {
            long long v2 = aplicarBoton(v1, b2);
            alcanzables.insert(v2);

            for (const string& b3 : botones) {
                long long v3 = aplicarBoton(v2, b3);
                alcanzables.insert(v3);
            }
        }
    }

    // El set evita contar dos veces el mismo número
    long long suma = 0;
    for (long long num : alcanzables) {
        suma += num;
    }
    return suma;
}

int main() {
    // Prueba con el ejemplo del enunciado
    vector<string> ejemplo = {"[9]", "[*9]", "[/2]", "[1->9]", "[oct]", "[bksp]"};
    cout << "Test ejemplo (debe dar 4268): " << resolverParte1(ejemplo) << endl;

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
    cout << "Suma de numeros alcanzables (Parte 1): " << resolverParte1(botones) << endl;

    return 0;
}
