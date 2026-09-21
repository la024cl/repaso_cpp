#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ifstream archivo("hola.txt", ios::in);
    string palabra;

    if (archivo.is_open()) {
        getline(archivo, palabra);
        cout << "La frase completa del archivo: " << palabra << endl;
        
        archivo.close(); 
    } 
    else {
        cout << "No se pudo abrir el archivo" << endl;
    }

    return 0; 
}
