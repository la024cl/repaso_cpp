// // Ejemplos estructuras 
// #include <iostream>
// using namespace std;
// 
// struct bts {
//     string  nombre;
//     int edad;
// };
// bts miembrobts1 = {"Jugkook", 29};
// bts miembrobts2 = {"Jimin", 31};
// bts miembrobts3 = {"V", 30};
// bts miembrobts4 = {"Jin", 34};
// bts miembrobts5 = {"Suga", 33};
// bts miembrobts6 = {"RM", 32};
// bts miembrobts7 = {"J-Hope", 32};
// 
// int main(){
//     cout <<"nombre:" <<miembrobts1.nombre<<endl;
//     cout <<"edad:" <<miembrobts1.edad<<endl;
//     cout <<"nombre:" <<miembrobts2.nombre<<endl;
//     cout <<"edad:" <<miembrobts2.edad<<endl;
//     cout <<"nombre:" <<miembrobts3.nombre<<endl;
//     cout <<"edad:" <<miembrobts3.edad<<endl;
//     cout <<"nombre:" <<miembrobts4.nombre<<endl;
//     cout <<"edad:" <<miembrobts4.edad<<endl;
//     cout <<"nombre:" <<miembrobts5.nombre<<endl;
//     cout <<"edad:" <<miembrobts5.edad<<endl;
//     cout <<"nombre:" <<miembrobts6.nombre<<endl;
//     cout <<"edad:" <<miembrobts6.edad<<endl;
//     cout <<"nombre:" <<miembrobts7.nombre<<endl;
//     cout <<"edad:" <<miembrobts7.edad<<endl;
//     
//     return 0;
// }


//Segundo ejemplo de estructuras

#include <iostream>
using namespace std;

struct amorcito {
    string nombre;
    int edad;
    string fecha_de_novios;
    string fecha_de_cumple;
    string anime;
    float estatura;
};

amorcito miamor = {"Santiago",  26,  "19 de septiembre", "28 de diciembre", "goku", 1.83};

int main(){
    cout <<"nombre:" <<miamor.nombre<<endl;
    cout <<"edad:" <<miamor.edad<<endl;
    cout <<"fecha de novios:" <<miamor.fecha_de_novios<<endl;
    cout <<"fecha de cumple:" <<miamor.fecha_de_cumple<<endl;
    cout <<"anime:" <<miamor.anime<<endl;
    cout <<"estatura:" <<miamor.estatura<<endl;

    return 0;
}