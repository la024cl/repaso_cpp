#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ifstream archivo("banderas.txt");

    if (!archivo) {
        cerr << "No se pudo abrir banderas.txt" << endl;
        return 1;
    }

    int numero;

    // Las dos primeras lecturas encuentran numeros y no producen errores.
    for (int intento = 1; intento <= 2; ++intento) {
        archivo >> numero;
        cout << "Lectura " << intento << ": " << numero << endl;
    }

    // La siguiente lectura intenta guardar "3" en un int, y tambien funciona.
    archivo >> numero;
    cout << "Lectura 3: " << numero << endl;

    // Ahora el siguiente dato es "abc", que no se puede convertir a int.
    archivo >> numero;
    cout << "\nIntento leer \'abc\' como numero:" << endl;
    cout << "  good(): " << archivo.good() << endl;
    cout << "  fail(): " << archivo.fail() << endl;

    if (archivo.fail()) {
        // clear() quita el estado de error, pero no elimina "abc" del archivo.
        archivo.clear();

        string texto;
        archivo >> texto; // Consumimos el dato que causo el error.
        cout << "\nDespues de clear(), se retiro: " << texto << endl;
        cout << "  good(): " << archivo.good() << endl;
        cout << "  fail(): " << archivo.fail() << endl;
    }

    archivo.close();
    return 0;
}
