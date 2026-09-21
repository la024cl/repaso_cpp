// stream

#include <iostream>
#include <fstream>

using namespace std;

string linea; //variable
string texto; //variable

int main(){
    ifstream archivo ("archivo_ls.txt");
    if (archivo.is_open())
    {
        while ( getline (archivo,linea) )
        {
            texto = texto + linea + "\n";
            cout << texto << endl;
        }
        archivo.close();
    }

    else cout << "No se pudo abrir el archivo";
}