#include <iostream>
#include <cstring>

using namespace std;

struct direccion {
	char calle[20];
	int numero;
	char localidad[20];
	int cp;
	char provincia[60];
};

struct persona {
	char dni[11];
	char nombre[20];
	char apellido[20];
};

struct sucursal {
	int codigo;
	direccion direccion;
	persona gerente;
	persona coordinador;
};

struct datosEnvio {
	char traslado[7];
	int tiempo;
	int costo;
};


int codigoSucursal() {
	int codigo = 0;
	do {
		cout << "Ingrese un codigo de sucursal entre 1 y 10: ";
		cin >> codigo;
		cin.ignore();
	} while (codigo < 1 || codigo > 10);
	return codigo;
}

int validarCodigoSucursal() {
	int codigo = 0;
	codigo = codigoSucursal();

}

direccion ingresarDireccion() {
	cout << "----------------- Ingresar Direccion ------------------" << endl;
	direccion direccionIngreso;
	do {
		cout << "Ingrese calle de la sucursal: " << endl;
		cin.getline(direccionIngreso.calle, 20);
	} while(strlen(direccionIngreso.calle) == 0);
	
	do {
		cout << "Ingrese altura: " << endl;
		cin >> direccionIngreso.numero;
		cin.ignore();
	} while (direccionIngreso.numero == 0);
	
	do {
		cout << "Ingrese codigo postal: " << endl;
		cin >> direccionIngreso.cp;
		cin.ignore();
	} while (direccionIngreso.cp == 0);
	
	do {
		cout << "Ingrese localidad de la sucursal: " << endl;
		cin.getline(direccionIngreso.localidad, 20);
	} while(strlen(direccionIngreso.localidad) == 0);
	
	do {
		cout << "Ingrese provincia: " << endl;
		cin.getline(direccionIngreso.provincia, 60);
	} while (strlen(direccionIngreso.provincia) == 0);
	
	return direccionIngreso;
}

persona ingresarGerente() {
	persona gerenteIngreso;
	bool valido;
	cout << "----------------- Ingresar Gerente ------------------" << endl;
	do {
		valido = true;
		cout << "Ingresar DNI en formato nn.nnn.nnn: " << endl;
		cin.getline(gerenteIngreso.dni, 11);
		if (strlen(gerenteIngreso.dni) != 10) {
			valido = false;
		}
		else {
			for (int i = 0; i < 10; i++) {
				if (i == 2 || i == 6) {
					if (gerenteIngreso.dni[i] != '.') {
						valido = false;
					}
				}
				else {
					//lo anoto porque se que me voy a olvidar. Cuando comparo los numero entre comillas
					//comparo su codigo ascii osea el 0 = 48 y el 9 = 57. Los numeros estan entre 
					//esos codigos ascii. 
					if (gerenteIngreso.dni[i] >= '0' && gerenteIngreso.dni[i] <= '9') {
						valido = false;
					}
				}
				if (!valido) {
					cout << "Formato de DNI incorrecto. Vuelva a ingresarlo." << endl;
				}
			}
		}
	} while (!valido);
	do {
		cout << "Ingrese el nombre: " << endl;
		cin.getline(gerenteIngreso.nombre, 20);
	} while (strlen(gerenteIngreso.dni) == 0);
	do {
		cout << "Ingrese apellido: " << endl;
		cin.getline(gerenteIngreso.apellido, 20);
	} while (strlen(gerenteIngreso.dni) == 0);
	
	return gerenteIngreso;
}

persona ingresarCoordinador() {
	persona coordinadorIngreso;
	bool valido;
	cout << "----------------- Ingresar Coordinador ------------------" << endl;
	do {
		valido = true;
		cout << "Ingresar DNI en formato nn.nnn.nnn: " << endl;
		cin.getline(coordinadorIngreso.dni, 11);
		if (strlen(coordinadorIngreso.dni) != 10) {
			valido = false;
		}
		else {
			for (int i = 0; i < 10; i++) {
				if (i == 2 || i == 6) {
					if (coordinadorIngreso.dni[i] != '.') {
						valido = false;
					}
				}
				else {
					//lo anoto porque se que me voy a olvidar. Cuando comparo los numero entre comillas
					//comparo su codigo ascii osea el 0 = 48 y el 9 = 57. Los numeros estan entre 
					//esos codigos ascii. 
					if (coordinadorIngreso.dni[i] < '0' || coordinadorIngreso.dni[i] > '9') {
						valido = false;
					}
				}
				if (!valido) {
					cout << "Formato de DNI incorrecto. Vuelva a ingresarlo." << endl;
				}
			}
		}
	} while (!valido);

	do {
		cout << "Ingrese el nombre: " << endl;
		cin.getline(coordinadorIngreso.nombre, 20);
	} while (strlen(coordinadorIngreso.dni) == 0);
	
	do {
		cout << "Ingrese apellido: " << endl;
		cin.getline(coordinadorIngreso.apellido, 20);
	} while (strlen(coordinadorIngreso.dni) == 0);
	
	return coordinadorIngreso;
}

sucursal ingresarSucursal() {
	sucursal sucursalIngresada;
	sucursalIngresada.codigo = codigoSucursal();
	sucursalIngresada.direccion = ingresarDireccion();
	sucursalIngresada.gerente = ingresarGerente();
	sucursalIngresada.coordinador = ingresarCoordinador();
	
	return sucursalIngresada;
}

void mostrarDireccion(direccion direccion) {
	cout << "Direccion: " << direccion.cp << " | " << direccion.calle << ", " << direccion.numero << ", " << direccion.localidad << ", " << direccion.provincia << endl;
}

void mostrarGerente(persona gerente) {
	cout << "Gerente: " << gerente.dni << " | " << gerente.apellido << ", " << gerente.nombre << endl;
}

void mostrarCoordinador(persona coordinador) {
	cout << "Coordinador/a: " << coordinador.dni << " | " << coordinador.apellido << ", " << coordinador.nombre << endl;
}

void mostrarSucursal(sucursal sucursal) {
	cout << "\nSucursal " << sucursal.codigo << endl;
	mostrarDireccion(sucursal.direccion);
	mostrarGerente(sucursal.gerente);
	mostrarCoordinador(sucursal.coordinador);
	cout << "-----------------------------------" << endl;
}

void insertarSucursal(sucursal sucursales[10], sucursal sucursalIngresada) {
	int codigo = sucursalIngresada.codigo;
	sucursales[codigo - 1] = sucursalIngresada;
	mostrarSucursal(sucursalIngresada);
}


datosEnvio ingresarEnvio() {
	cout << "----------------- Ingresar datos de envio ------------------" << endl;
	datosEnvio datos;
	do {
		cout << "Ingrese el tipo de traslado avion o camion: " << endl;
		cin >> datos.traslado;
		cin.ignore();
	} while(strlen(datos.traslado) == 0);
	do {
		cout << "Ingrese el tiempo maximo de traslado en horas: " << endl;
		cin >> datos.tiempo;
		cin.ignore();
	} while (datos.tiempo < 0);
	do {
		cout << "Ingrese el costo por kilogramo: " << endl;
		cin >> datos.costo;
		cin.ignore();
	} while (datos.costo < 0);

	return datos;
}

void ingresarDatos (int codigo, datosEnvio matriz[][3]) {
	char categoria[4] = "PMG";
	for (int i = 0; i < 3; i++) {
		cout << "--------- Categoria " << categoria[i] << " ---------" << endl;
		matriz[codigo - 1][i] = ingresarEnvio();
	}
}

void mostrarDatosEnvio(int codigo, datosEnvio matriz[][3]) {
	char categoria[4] = "PMG";
	cout << "Sucursal " << codigo << endl;
	for (int i = 0; i < 3; i++) {
		cout << "--------- Categoria " << categoria[i] << " ---------"<< endl;
		cout << "Categoria " << categoria[i] << " :" << "costo por kilogramo de $" << matriz[codigo - 1][i].costo << endl;
		cout << "/Tiempo maximo de entrega de " << matriz[codigo - 1][i].tiempo << endl;
		cout << "traslado del tipo " << matriz[codigo - 1][i].traslado << endl;
	}
}



char datosPaquete(float &largo, float &alto, float &ancho, float &peso) {
	do {
		cout << "Ingrese el peso del paquete (en gramos): ";
		cin >> peso;
		cin.ignore();
	} while (peso < 100);

	do {
		cout << "Ingrese el largo del paquete (en cm): ";
		cin >> largo;
		cin.ignore();
	} while (largo < 0);

	do {
		cout << "Ingrese el alto del paquete (en cm): ";
		cin >> alto;
		cin.ignore();
	} while (alto < 0);

	do {
		cout << "Ingrese el ancho del paquete (en cm): ";
		cin >> ancho;
		cin.ignore();
	} while (ancho < 0);

	if (peso >= 100 && peso <= 5000 && alto <= 50 && ancho <= 50 && largo <= 50) {
		return 'p'; 
	}
	else if (peso <= 10000 && alto <= 100 && ancho <= 100 && largo <= 100) {
		return 'm';
	}
	else if (peso <= 20000 && alto <= 150 && ancho <= 150 && largo <= 150) {
		return 'g';
	}
}

int categoriaPaquete(float &largo, float &alto, float &ancho, float &peso) {
	char categoria = datosPaquete(largo, alto, ancho, peso);
	int categoriaMatriz = 0;
	char categorias[4] = "PMG";
	for (int i = 0; i < 3; i++) {
		if (categorias[i] == categoria) {
			categoriaMatriz = i;
		}
	}
	return categoriaMatriz;
}

void ingresarDatosPaquete(int codigo, datosEnvio matriz[][3], sucursal sucursales[10]) {
	float largo = 0, alto = 0, ancho = 0, peso = 0; 
	char categorias[4] = "PMG";
	int categoriaMatriz = categoriaPaquete(largo, alto, ancho, peso);
	cout << "-------------------------------" << endl;
	cout << "COTIZACION" << endl;
	cout << "Costo Total del Envio: $" << matriz[codigo-1][categoriaMatriz].costo * peso << endl;
	cout << "-------------------------------" << endl;
	cout << "DATOS DEL PAQUETE: " << endl;
	cout << "Categoria: " << categorias[categoriaMatriz]<< endl;
	cout << "Costo por kilogramo "<< matriz[codigo-1][categoriaMatriz].costo << endl;
	cout << "/Tiempo maximo de entrega de  "<< matriz[codigo-1][categoriaMatriz].tiempo << " horas" << endl;
	cout << "Forma de traslado:  "<< matriz[codigo-1][categoriaMatriz].traslado << endl;
	cout << "-------------------------------" << endl;
	cout << "DATOS DE SUCURSAL DESTINO: " << endl;
	mostrarSucursal(sucursales[codigo-1]);
}

void saludo () {
	cout << "Bienvenido al sistema de cotizacion de envios." << endl;
	cout << "-----------------------------------------------" << endl;
}

void despedida () {
	cout << "Gracias por utilizar el sistema de cotizacion de envios." << endl;
	cout << "-----------------------------------------------" << endl;
}

int main() {
	sucursal sucursales[10];
	sucursal sucursalIn;
	datosEnvio envios[10][3];
	int codigo = 0;
	char opcion;
	
	do {
		cout << "\nOpcion S: Ingresar una sucursal." << endl;
		cout << "Opcion E: Ingresar los datos de envio de una sucursal." << endl;
		cout << "Opcion C: Cotizar un envio." << endl;
		cout << "Opcion X: Salir." << endl;
		cout << "Ingrese una opcion: ";
		cin >> opcion;
		cin.ignore(); 
		
		switch (opcion) {
			case 'S': 
				sucursalIn = ingresarSucursal();
				insertarSucursal(sucursales, sucursalIn);
				break;
			case 'E': 
				codigo = validarCodigoSucursal();
				ingresarDatos(codigo, envios);
				mostrarDatosEnvio(codigo, envios);
				break;
			case 'C': 
				codigo = validarCodigoSucursal();
				ingresarDatosPaquete(codigo, envios, sucursales);
				break;
			case 'X':
				cout << "Saliendo del programa..." << endl;
				break;
			default:
				cout << "Opcion invalida. Intente nuevamente." << endl;
		}
		
	} while (opcion != 'X');
	
	return 0;
}
