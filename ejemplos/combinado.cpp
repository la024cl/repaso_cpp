// #include <fstream>
//#include <iostream>

//using namespace std;

//int main() {
 //   {
   //     ofstream archivo("hola.txt", ios::out | ios::app);
     //   if (!archivo) {
       //     cerr << "No se pudo abrir hola.txt\n";
         //   return 1;
        //}
       // archivo << "Hola, como estas.\n";
    //}

   // {
    //    ifstream archivo("hola.txt", ios::in);
      //  string linea;
      //  cout << "holaaa\n";
      //  while (getline(archivo, linea)) {
        //    cout << linea << '\n';
       // }
   // }

    //return 0;
//}

// 2do ejemplo
#include <iostream>
#include <fstream>

using namespace std;

int main() {
    string linea;
    ofstream archivoSalida("hola.txt", ios::app);
    archivoSalida << "Kio pues.\n";
    archivoSalida.close(); 

    ifstream archivoEntrada("hola.txt");
    cout << "Contenido del archivo" << endl;
    while (getline(archivoEntrada, linea)) {
        cout << linea << endl;
    }
    archivoEntrada.close(); 

    return 0;
}

