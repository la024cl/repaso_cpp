#include <iostream>
#include <fstream>
using namespace std;

struct Transaccion{
	char tipo;
	long monto;
};

struct Cliente{
	char nombre[20];
	char numeroCuenta[10];
	char tipoCuenta;
	char numeroTransacciones;
	Transaccion * transacciones;
};

int main()
{
	return 0;
}

Cliente * leerArchivo()
{
	fstream binario;
	Cliente * clientes, aux;
	int numClientes=0;
	binario.open("archivo.hbt",ios::binary|ios::in);
	if(!binario.fail())
	{
		while(!binario.eof())
		{
			binario.read((char *)&aux,sizeof(Cliente));
			numClientes++;
		}
		binario.seekg(0);
		clientes = new Cliente[numClientes];
		for(int i=0;i<numClientes;i++)
		{
			binario.read((char*)(clientes+i),sizeof(Cliente));
			(clientes+i)->transacciones = new Transaccion[stoi((clientes+i)->numeroTransacciones)];
		}
	}
	binario.close();
	return clientes;
}

Cliente * realizarCopia(Cliente * clientes,Cliente * clienteNuevo, int * numClientes)
{
	Cliente * aux2;
	if(clientes == nullptr)
	{
		*numClientes = *numClientes + 1;
		clientes = new Cliente [*numClientes];
		*(clientes+*numClientes-1) = *clienteNuevo;
	}else{
		aux2 = &clientes[0];
		*numClientes = *numClientes + 1;
		clientes = new Cliente [*numClientes];
		for(int i=0; i<*numClientes-1;i++)
		{
			*(clientes+i) = *(aux2+i);
		}
		*(clientes+*numClientes-1) = *clienteNuevo;
		delete [] aux2;
	}
	
	return &clientes[0];
}

Cliente * leerArchivo2()
{
	fstream binario;
	Cliente * clientes= nullptr;
	Cliente aux;
	int numClientes=0;
	binario.open("archivo.hbt",ios::binary|ios::in);
	if(!binario.fail())
	{
		while(!binario.eof())
		{
			binario.read((char*)&aux,sizeof(Cliente));
			clientes = realizarCopia(clientes,&aux,&numClientes);
			(clientes+numClientes-1)->transacciones = new Transaccion[stoi((clientes+numClientes-1)->numeroTransacciones)];
		}
	}
	binario.close();
	return clientes;
}

long sumatoriaMontos(Transaccion * transacciones, int numTransacciones,char tipoCD)
{
	long total = 0;
	for(int i=0;i<numTransacciones;i++)
	{
		if((transacciones+i)->tipo==tipoCD){
			total = total + (transacciones+i)->monto;
		}
	}
	return total;
}

long obtenerTotalSaldo(Transaccion * transacciones, int numTransacciones)
{
	long total = sumatoriaMontos(transacciones,numTransacciones,'C')-sumatoriaMontos(transacciones,numTransacciones,'D');
	return total;
}

void escribirArchivo(Cliente * clientes, int numClientes,const char * ruta)
{
	ofstream datosCliente;
	datosCliente.open(ruta,ios::out);
	for(int i=0; i<numClientes;i++)
	{
		datosCliente <<"Nombre: " <<(clientes+i)->nombre<<endl;
		datosCliente <<"Cuenta: " <<(clientes+i)->cuenta<<endl;
		if((clientes+i)->tipoCuenta == 'A')
		datosCliente <<"Tipo de cuenta: Ahorros"<<endl;
		else
		datosCliente <<"Tipo de cuenta: Corriente"<<endl;
		datosCliente <<"Total en cuenta: "<<obtenerTotalSaldo((clientes+i)->transacciones,stoi((clientes+i)->numeroTransacciones))<<endl;
		datosCliente <<"Total creditos: "<<sumatoriaMontos((clientes+i)->transacciones,stoi((clientes+i)->numeroTransacciones,'C')<<endl;
		datosCliente <<"Total debitos: "<<sumatoriaMontos((clientes+i)->transacciones,stoi((clientes+i)->numeroTransacciones,'D')<<endl;
		datosCliente <<"Numero de transacciones en el archivo: "<<(clientes+i)->numeroTransacciones<<endl;
	}
	datosCliente.close()
}


