#include<iostream>
#include<fstream>
#include<cstdlib>
using namespace std;
//punto 1
struct Transaccion
{
	char tipoTransaccion;
	long monto;
};
//punto 2
struct Cuenta
{
	char nombre[20];
	char cuenta[10];
	char tipoCuenta;
	int numTransacciones;
	Transaccion * transacciones = new Transaccion[numTransacciones];
};
Cuenta  leerArchivoBin(const char *);
long sumatoriaMontosTransaccion(Transaccion * ,int ,char );
long calcularSaldoTotalCuenta(Transaccion * ,int );
void escribirArchivoCuentas(Cuenta *,const char * );

int main()
{
	string nombreArchivoBin,nombreArchivoTexto;
	cout <<"Digite el nombre del archivo binario: ";
	getline(cin,nombreArchivoBin);
	Cuenta cuenta = leerArchivoBin(nombreArchivoBin.c_str());
	cout <<"Digite el nombre del archivo de texto: ";
	getline(cin,nombreArchivoTexto);
	escribirArchivoCuentas(&cuenta,nombreArchivoTexto.c_str());
	return 0;
}
//punto 3
Cuenta leerArchivoBin(const char * archivo)
{
	ifstream in;
	Cuenta cuenta;
	in.open(archivo,ios::binary);
	if(in.fail())
	{
		cout <<"El archivo no se pudo abrir o no existe"<<endl;
		exit(1);
	}
	else
	{
		while(!in.eof())
		{
			in.read((char*)&cuenta,sizeof(Cuenta));
		}
		in.close();
		return cuenta;
	}
}
//punto 4
long sumatoriaMontosTransaccion(Transaccion * transacciones,int numTransacciones,char tipo)
{
	long total = 0;
	for(int i=0; i<numTransacciones;i++)
	{
		if((transacciones+i)->tipoTransaccion == tipo)
		{
			total+= (transacciones+i)->monto;
		}
	}
	return total;
}
//punto 5
long calcularSaldoTotalCuenta(Transaccion * transacciones,int numTransacciones)
{
	return sumatoriaMontosTransaccion(transacciones,numTransacciones,'C')-sumatoriaMontosTransaccion(transacciones,numTransacciones,'D');
}
//punto 6
void escribirArchivoCuentas(Cuenta * cuenta,const char * nombreArchivo)
{
	ofstream out;
	out.open(nombreArchivo);
	if(out.fail())
	{
		cout <<"El archivo no se pudo abrir o no existe"<<endl;
		exit(1);
	}else{
		out <<"Cliente: "<<cuenta->nombre<<endl;
		out <<"Cuenta: "<<cuenta->cuenta<<endl;
		if((cuenta)->tipoCuenta=='A'){
			out <<"Tipo de cuenta: "<<"Ahorros"<<endl;
		}
		else
		{
			out <<"Tipo de cuenta: "<<"Corriente"<<endl;
		}
		out <<"Total en cuenta: "<<calcularSaldoTotalCuenta(cuenta->transacciones,cuenta->numTransacciones)<<endl;
		out <<"Total en creditos: "<<sumatoriaMontosTransaccion(cuenta->transacciones,cuenta->numTransacciones,'C')<<endl;
		out <<"Total en debitos: "<<sumatoriaMontosTransaccion(cuenta->transacciones,cuenta->numTransacciones,'D')<<endl;
		out <<"Numero de transacciones en archivo: "<<cuenta->numTransacciones<<endl;
		out.close();
	}
}
