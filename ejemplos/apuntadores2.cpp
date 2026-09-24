#include <iostream>
using namespace std;

struct persona {
    char nombre[30];
    int edad;
};

persona persona_actual;
persona *puntero_p = &persona_actual;

void pedirdatos();
void mostrardatos(persona *);

int main() {
    pedirdatos();
    mostrardatos(puntero_p);
    return 0;
}

void pedirdatos() {
    cout << "Digite su nombre: ";
    cin.getline(puntero_p->nombre, 30);

    cout << "Digite su edad: ";
    cin >> puntero_p->edad;
}

void mostrardatos(persona *puntero_p) {
    cout << "\nSu nombre: " << puntero_p->nombre << endl;
    cout << "\nSu edad: " << puntero_p->edad << endl;
}