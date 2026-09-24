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

// Agregar un vuelo a un avion 
void agregarVueloAvion(Compania * compania, char * infoVuelo)
{
	char * token;
	Avion * avion;
	char codigoAvion[10];
	Vuelo vuelo;
	Vuelo * aux;
	
	token = strtok(infoVuelo,","); // rfogtog, 965795, bogota, rio janeiro, 23/09
	strcpy(codigoAvion,token);
	token = strtok (NULL, ",");
	strcpy(vuelo.codigoVuelo,token);
	token = strtok (NULL, ",");
	strcpy(vuelo.origen, token);
	token = strtok (NULL, ",");
	strcpy(vuelo.destino, token);
	token = strtok (NULL, ",");
	strcpy(vuelo.fecha, token);
	
	avion = buscarAvion(compania,codigoAvion);
	if(avion != nullptr)
	{
		vuelo.asientos = new Asiento[avion->numAsientos];
		avion->numVuelos = avion->numVuelos + 1;
		if(avion->vuelos == nullptr)
		{
			avion->vuelos = new Vuelo [avion->numVuelos];
			*(avion->vuelos+(avion->numVuelos-1))=vuelo;
		}
		else
		{
			aux = avion->vuelos;
			avion->vuelos = new Vuelo [avion->numVuelos];
			for(int i=0; i<avion->numVuelos-1;i++)
			{
				*(avion->vuelos+i) = *(aux+i);
			}
			*(avion->vuelos+(avion->numVuelos-1))=vuelo;
			delete [] aux;
		}
	}
}

// Leer el archivo de texto
void cargarVuelosDesdeArchivo(Compania * compania) {
    ifstream archivo("vuelos.txt");
    
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo vuelos.txt" << endl;
        return;
    }
    char linea[200];
    
        while (archivo.getline(linea, 200)) {
			agregarVueloAvion(compania, linea);
    }
    archivo.close();
}

// Generar reporte de vuelos
void generarReporte(Compania * compania, char * origen)
{
    ofstream out("vuelosOrigen.txt");
    ofstream bin("vuelosOrigen.dat", ios::binary);
    
    for(int i = 0; i < compania->numAviones; i++)
    {
        Avion * avionActual = compania->aviones + i; 
    
        for(int j = 0; j < avionActual->numVuelos; j++)
        {
            Vuelo * vueloActual = avionActual->vuelos + j; 
            
            if(strcmp(vueloActual->origen, origen) == 0)
            {
                out << vueloActual->codigoVuelo << ","
                    << vueloActual->origen << ","
                    << vueloActual->destino << ","
                    << vueloActual->fecha << endl;
                bin.write((char*)vueloActual, sizeof(Vuelo));
            }
        }
    }
    
    out.close();
    bin.close();
    cout << "Archivos de texto y binario creados correctamente." << endl;
}
