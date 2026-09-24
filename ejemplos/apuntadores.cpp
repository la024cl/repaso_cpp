#include <iostream>
using namespace std;

int main() {
    int numero = 5;       
    int *p = &numero;    

    cout << "Valor: " << *p << endl;   

    *p = 20;                         
    cout << "Nuevo valor: " << numero << endl; 

    return 0;
}
