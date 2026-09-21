// ofstream
#include <iostream>
#include <fstream>

using namespace std;

int main(){
    ofstream archivo ("archivo_ls.txt");
    if (archivo.is_open())
    {
        archivo << "me gusta jungkook" << endl;
        archivo.close();
    }
    else cout << "No se pudo abrir el archivo";
}