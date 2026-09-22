// ejemplo de escritura de un archivo binario

#include <iostream>
#include <fstream>

using namespace std;

struct estudiante {
    char nombre[30];
    int edad;
    float nota;
};

int main() {
    estudiante s = {"Alice", 21, 90.2};

    ofstream file("persona.dat", ios::binary | ios::app);
    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "Datos con exito" << endl;
    return 0;
}