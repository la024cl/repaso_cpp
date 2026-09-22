// leer los datos del texto persona.dat

#include <iostream>
#include <fstream>
using namespace std;

struct estudiante {
    char nombre[30];
    int edad;
    float nota;
};

int main() {
    estudiante s;

    ifstream file("persona.dat", ios::binary);
    file.read((char*)&s, sizeof(s));
    file.close();

    cout << "Nombre: " << s.nombre << "\nEdad: " << s.edad << "\nNotas: " << s.nota << endl;
    return 0;
}