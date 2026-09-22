// ejemplo apertura de archivos 

#include <iostream>
#include <fstream>

using namespace std;

int main (){
    ofstream archivo("hola.txt", ios::out | ios::ate);

    if (archivo.is_open()) {
        archivo << "hola mariangel bien o q socia" << endl;
        archivo.close(); // Guarda los datos en el disco
        cout << "Texto guardado con exito." << endl;
    } 
    else {
        cout << "No se pudo abrir el archivo";
    }
}

