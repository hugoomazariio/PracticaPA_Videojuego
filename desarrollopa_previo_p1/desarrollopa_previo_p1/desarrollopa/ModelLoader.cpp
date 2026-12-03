#include "ModelLoader.h"
#include "Triangle.h"
#include <iostream>

// Este método recibe un caracter de texto correspondiente a una línea del archivo obj y devuelve un Vector3D 
// correspondiente al punto definido en el archivo obj.

Vector3D ModelLoader::parseObjLineToVector3D(const string& line) {
	
	istringstream stringStream(line); // Creamos un stream a partir de la línea del archivo obj. 
									  // Al ser una herramienta de flujo, podemos usar el operador de flujo sobre cadenas de caracteres.
	float xCoord, yCoord, zCoord;
	string lineId; // Para ver si es v, vn o f. En este caso, nos interesa que sea v o vn.

	stringStream >> lineId >> xCoord >> yCoord >> zCoord;

	Vector3D calculatedVector(xCoord, yCoord, zCoord); // Creamos un vector3D a partir de las coordenadas leídas del archivo obj.
	return calculatedVector * this->scale; // Devolvemos el vector3D escalado según la escala definida en el ModelLoader.
}

Triangle ModelLoader::parseObjLineToTriangle(const string& line) {
	istringstream stringStream(line); // Creamos un stream a partir de la línea del archivo obj. 
	// Al ser una herramienta de flujo, podemos usar el operador de flujo sobre cadenas de caracteres.

	char c; // Guardamos las cosas que no nos hace falta
	int indexVertex0, indexVertex1, indexVertex2;
	int indexNormal0, indexNormal1, indexNormal2;

	// Usando el operador de flujo vamos leyendo.
	stringStream >> c;
	stringStream >> indexVertex0 >> c >> c >> indexNormal0;
	stringStream >> indexVertex1 >> c >> c >> indexNormal1;
	stringStream >> indexVertex2 >> c >> c >> indexNormal2;

	// Mi vertice 0 es el que está en la posición indexVertex0 - 1 del vector de vértices. Lo mismo para los demás (con la normal también).
	Vector3D vertex0 = this->vertexes[indexVertex0 - 1];
	Vector3D vertex1 = this->vertexes[indexVertex1 - 1];
	Vector3D vertex2 = this->vertexes[indexVertex2 - 1];
	Vector3D normal = this->normals[indexNormal0 - 1];

	
	Triangle parsedTriangle(vertex0, vertex1, vertex2, normal, normal, normal);
	// Creamos un triángulo a partir de los índices leídos del archivo obj.
	
	return parsedTriangle;
}

Triangle ModelLoader::center(Triangle triangle) {
	Vector3D modelCenter(
		this->minX + this->getWidth() / 2.0,
		this->minY + this->getHeight() / 2.0,
		this->minZ + this->getLength() / 2.0);
	Triangle centeredTriangle(
		triangle.GetVertex0() - modelCenter,
		triangle.GetVertex1() - modelCenter,
		triangle.GetVertex2() - modelCenter,
		triangle.GetNormal1(),
		triangle.GetNormal2());
	return centeredTriangle;
}

// Actualiza los valores máximos y mínimos en cada eje y cada vez que se lee un vértice
void ModelLoader::calcBoundaries(Vector3D vertex) {
	this->maxX = fmax(this->maxX, vertex.GetX());
	this->maxY = fmax(this->maxY, vertex.GetX());
	this->maxZ = fmax(this->maxZ, vertex.GetX());
	this->minX = fmax(this->minX, vertex.GetX());
	this->minY = fmax(this->minY, vertex.GetX());
	this->minZ = fmax(this->minZ, vertex.GetX());

	// Gracias a esto podemos obtener el centro del modelo y utilizarlo para modificar sy posición
}

void ModelLoader::LoadModel(const string& filePath) {
	// Para leer en un archivo obj. USAMOS IFSTREAM!!!
	try {
		ifstream objFile(filePath); // Instancia el archivo
		if (objFile.is_open()) { // Si está abierto el archivo
			string line; // Variable temporal para almacenar cada línea del archivo
			int count = 0;
			while (getline(objFile, line)) { // Leemos la primera línea del archivo de texto.
				if (line[0] == 'v' && line[1] == 'n') {
					
					// Lee hasta que ve el retorno de linea. Si la primera linea es una v, luego mira si su segunda es una n. 
					//Devolverá un vector3D y luego se hace un pushback al array de normales.
					Vector3D normal = this->parseObjLineToVector3D(line); // Se parsea la línea a un vector3D
					this->normals.push_back(normal);
					cout << "Guardado normal: " << normal.GetX() << ", " << normal.GetY() << ", " << normal.GetZ() << endl;

				}else if (line[0] == 'v') {
					// Lee hasta que ve el retorno de linea. Si la primera linea es una v. 
					//Devolverá un vector3D y luego se hace un pushback al array de vertex.
					Vector3D vertex = this->parseObjLineToVector3D(line);
					this->vertexes.push_back(vertex);
					cout << "Guardado vértice: " << vertex.GetX() << ", " << vertex.GetY() << ", " << vertex.GetZ() << endl;

				}else if (line[0] == 'f') {
					
					// Lee hasta que ve el retorno de linea. Si la primera linea es una f.
					// Devolverá un triángulo y luego se hace un pushback al array de triangulos del modelo.
					Triangle triangle  = this->parseObjLineToTriangle(line);
					this->model.AddTriangle(triangle);
				}
			}
			objFile.close(); // Cerramos el archivo
		}
		else {
			cout << "Ruta incorrecta: " << filePath << endl;
		}
	}
	catch (exception& ex) {
		cout << "Excepcion al procesar el archivo" << filePath << endl;
		cout << ex.what() << endl;
	}
}

void ModelLoader::Clear() {
	this->vertexes.clear();   // vértices leídos del archivo obj anterior
	this->normals.clear();    // normales leídas del archivo obj anterior
	this->model.Clear();      // vacía los triángulos del modelo (usa Model::Clear)
	this->minX = 1e12;
	this->maxX = -1e12;
	this->minY = 1e12;
	this->maxY = -1e12;
	this->minZ = 1e12;
	this->maxZ = -1e12;
}