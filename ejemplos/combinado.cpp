#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    // ios::out | ios::trunc: escribe y borra el contenido anterior.
    {
        ofstream archivo("hola.txt", ios::out | ios::trunc);
        if (!archivo) {
            cerr << "No se pudo abrir hola.txt\n";
            return 1;
        }
        archivo << "Hola, como estas.\n";
    }

    // ios::app: conserva el contenido y escribe al final.
    {
        ofstream archivo("hola.txt", ios::out | ios::app);
        archivo << "Esta linea fue agregada con ios::app.\n";
    }

    // ios::in: lee el contenido como texto.
    {
        ifstream archivo("hola.txt", ios::in);
        string linea;
        cout << "Lectura con ios::in:\n";
        while (getline(archivo, linea)) {
            cout << linea << '\n';
        }
    }

    // ios::in | ios::out: permite leer y escribir con el mismo flujo.
    {
        fstream archivo("hola.txt", ios::in | ios::out);
        if (!archivo) {
            cerr << "No se pudo abrir hola.txt para lectura y escritura\n";
            return 1;
        }

        archivo.seekp(0, ios::end);
        archivo << "Escrito con lectura y escritura combinadas.\n";
        archivo.flush();

        archivo.seekg(0);
        string linea;
        cout << "\n Lectura despues de escribir con fstream:\n";
        while (getline(archivo, linea)) {
            cout << linea << '\n';
        }
    }

    return 0;
}
