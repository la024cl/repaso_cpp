// ofstream
#include <fstream>
#include <iostream>

using namespace std;

int main() {
    ofstream archivo("archivo_ls.txt");

    if (!archivo) {
        cerr << "No se pudo abrir el archivo\n";
        return 1;
    }

    archivo << "me gusta jungkook\n";
    archivo << "me gusta santigo\n";
    archivo.close();

}