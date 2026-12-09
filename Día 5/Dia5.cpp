#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>
#include <cstdio>

using namespace std;


long long aplicarBoton(long long x, const string& btn) {
  
    string op = btn;
    if (!op.empty() && op.front() == '[') op.erase(0, 1);
    if (!op.empty() && op.back() == ']') op.pop_back();

    if (op == "bksp") {
        return x / 10;
    }
    if (op == "oct") {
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
        long long a = stoll(op.substr(1));
        return x * a;
    }
    if (!op.empty() && op[0] == '/') {
        long long a = stoll(op.substr(1));
        return x / a;
    }
    size_t flecha = op.find("->");
    if (flecha != string::npos) {
        char a = op[0];
        char b = op[flecha + 2];
        string s = to_string(x);
        for (char& c : s) {
            if (c == a) c = b;
        }
        return stoll(s);
    }

    
    if (x == 0) return stoll(op);
    return stoll(to_string(x) + op);
}

long long resolverParte1(const vector<string>& botones) {
    set<long long> alcanzables;
    alcanzables.insert(0); 

   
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

    long long suma = 0;
    for (long long num : alcanzables) {
        suma += num;
    }
    return suma;
}

int main() {
    
    vector<string> ejemplo = {"[9]", "[*9]", "[/2]", "[1->9]", "[oct]", "[bksp]"};
    cout << "Test ejemplo (debe dar 4268): " << resolverParte1(ejemplo) << endl;

   
    ifstream archivo("Microondas.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir Text.txt." << endl;
        return 1;
    }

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