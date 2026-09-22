#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

// Definir estructura del pasajero y asientos
struct Pasajero {
    char nombre [50];
    char apellido [50];
    int documento;
    char nacionalidad [30];
};

struct Asientos{
    int numero_asiento;
    bool ocupado;
    Pasajero pasajero;
};

struct Vuelo {
    char codigoVuelo[10];
    char origen[50];
    char destino[50];
    char fecha[11];
    Asientos* asientos; 
};

struct Avion {
    char nombre[50];
    char codigoAvion[10];
    int numero_asientos;
    Vuelo* vuelos; // Arreglo dinámico de vuelos
    int numVuelos; // Para controlar cuántos vuelos tiene
};

struct Compania {
    Avion* aviones;    // Arreglo dinámico
    int numAviones;    // Contador
};

// Agregar un avion a la compañia

Avion * agregaravioncompania(Compania * compania, Avion avion) { 
	Avion * aux;
	compania->numAviones = compania->numAviones + 1;
	
	if(compania->aviones == nullptr) {
		compania->aviones = new Avion[compania->numAviones];
		*(compania->aviones + (compania->numAviones - 1)) = avion;
	}
	else {
		aux = compania->aviones;
		compania->aviones = new Avion[compania->numAviones];
		for(int i = 0; i < compania->numAviones - 1; i++) {
			*(compania->aviones + i) = *(aux + i);
		}
		*(compania->aviones + (compania->numAviones - 1)) = avion;
		delete [] aux;
	}		
	return compania->aviones; 
}

// Buscar avion por codigo
Avion * buscarAvion(Compania * compania, char * codigoAvion)
{
	for(int i = 0; i<compania->numAviones;i++)
	{
		if(strcmp( (compania->aviones+i)->codigoAvion,codigoAvion)==0)
		{
			return (compania->aviones+i);
		}
	}
	return nullptr;
}
