#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
using namespace std;

//PUNTO 1
struct Pasajero{
	char nombre [50];
	char apellido [50];
	int documento;
	char nacionalidad [30];
};

struct Asiento{
	int numeroAsiento;
	bool ocupado = false;
	Pasajero pasajero;
};

//ESTRUCTURAS QUE SE CONSIDERAN QUE YA ESTAN IMPLEMENTADAS
struct Vuelo{
	char codigoVuelo[10];
	char origen [50];
	char destino [50];
	char fecha [11];
	Asiento * asientos;
};

struct Avion{
	char empresa[50];
	char codigoAvion[10];
	Vuelo * vuelos = nullptr;
	int numAsientos;
	int numVuelos = 0;
};


struct Compania
{
	Avion * aviones = nullptr;
	int numAviones = 0;
};

void leerArchivo(Compania * compania);
void agregarAvionesCompania(Compania * compania, Avion avion);
void agregarVueloAvion(Compania * compania, char * infoVuelo);
Avion * buscarAvion(Compania * compania, char * codigoAvion);
void generarReporte(Compania * compania, char * origen);

int main()
{
	Compania compania;
	leerArchivo(&compania);
	char origen[] = "ogo";
	generarReporte(&compania,origen);
	
}

//PUNTO 2
Avion * agregarAvionesCompania(Compania * compania, Avion avion)
{
	Avion * aux;
	compania->numAviones = compania->numAviones+1;
	if(compania->aviones == nullptr)
	{
		compania->aviones = new Avion [compania->numAviones];
		*(compania->aviones+(compania->numAviones-1))=avion;
	}
	else
	{
		aux = compania->aviones;
		compania->aviones = new Avion [compania->numAviones];
		for(int i=0; i<compania->numAviones -1;i++)
		{
			*(compania->aviones+i) = *(aux+i);
		}
		*(compania->aviones+(compania->numAviones-1))=avion;
		delete [] aux;
	}		
}

//PUNTO 3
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

//PUNTO 4
void agregarVueloAvion(Compania * compania, char * infoVuelo)
{
	char * token;
	Avion * avion;
	char codigoAvion[10];
	Vuelo vuelo;
	Vuelo * aux;
	
	token = strtok(infoVuelo,",");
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

//PUNTO 5
void leerArchivo(Compania * compania)
{
	fstream stream;
	char empresa [50];
	char infoVuelo[100];
	char siguiente='\0';
	char * codigoAvion;
	int numAsientos;
	Avion avion;
	Vuelo vuelo;
	
	stream.open("vuelos.txt",ios::in);
	if(!stream.fail())
	{
		
		while(!stream.eof())
		{
			stream.getline(avion.empresa,50);
			siguiente = stream.peek();
			while(siguiente != '\n')
			{
				if(siguiente == ',')
				{
					stream.ignore(1);
				}
				stream.getline(avion.codigoAvion,10,'-');
				stream >> avion.numAsientos;
				agregarAvionesCompania (compania,avion);
				siguiente = stream.peek();
			}
			stream.ignore();
			
			stream.getline(infoVuelo,200);
			while(strcmp(infoVuelo,"#")!=0 )
			{
				agregarVueloAvion(compania,infoVuelo);
				stream.getline(infoVuelo,200);
			}		
		}
			stream.close();
		}
	else
	{
		cout <<"No se pudo abrir el archivo"<<endl;
		exit(1);
	}	
}

//PUNTO 6
void generarReporte(Compania * compania, char * origen)
{
	ofstream out;
	ofstream bin;
	out.open("vuelosOrigen.txt");
	bin.open("vuelosOrigen.dat",ios::binary);
	
	for(int i=0; i<compania->numAviones;i++)
	{
		for(int j = 0; j<(compania->aviones+i)->numVuelos;j++)
		{
			if(strstr(((compania->aviones+i)->vuelos+j)->origen,origen)!=NULL){
				out <<((compania->aviones+i)->vuelos+j)->codigoVuelo<<",";
				out <<((compania->aviones+i)->vuelos+j)->origen<<",";
				out <<((compania->aviones+i)->vuelos+j)->destino<<",";
				out <<((compania->aviones+i)->vuelos+j)->fecha<<endl;
				Vuelo * vuelo = ((compania->aviones+i)->vuelos+j);
				bin.write((char*)vuelo,sizeof(Vuelo));
			}
			
		}
	}
	out.close();
	bin.close();
	cout <<"Se ha generado correctamente los archivos de texto y binario";
}
