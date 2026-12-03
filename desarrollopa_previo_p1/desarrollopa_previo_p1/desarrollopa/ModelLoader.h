#pragma once
#include "Model.h"
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;
// Clase para instanciar modelos a partir de archivos obj. Herramienta para sacar la información.
// Esta clase no hereda de solid, sino que se encarga de crear un modelo a partir de un archivo obj. 
// No tiene sentido que sea un solid, ya que no tiene una representación gráfica propia, 
// sino que se encarga de crear un modelo a partir de un archivo obj. Por eso no hereda de Solid.


class ModelLoader
{
private:
	Model model; // para almacenar el modelo generado, destino de información del archivo
	
	float scale; // Para la escala a aplicar al modelo.
	
	bool centered;
	// Seis float para almacenar los valores máximos y mínimos de X, Y y Z de los vértices leídos del archivo 
	// Float xyz, para determinar el centro geométrico del modelo. Esto es para poder centrar el modelo en el origen de coordenadas.
	float maxX, maxY, maxZ;
	float minX, minY, minZ;

	inline float getWidth() { return this->maxX - this->minX; } 	// Devuelve la diferencia entre el máximo y el mínimo en el eje X.
	inline float getHeight() { return this->maxY - this->minY; } 	// Devuelve la diferencia entre el máximo y el mínimo en el eje Y.
	inline float getLength() { return this->maxZ - this->minZ; } 	// Devuelve la diferencia entre el máximo y el mínimo en el eje Z.

	// Colección que miran los vértices de los triangulos. Lo mismo para las normales.
	vector<Vector3D> vertexes;  //v son las xyz de los vértices leídos del archivo. (en el obj)
							
	vector<Vector3D> normals;  // vn son las xyz de las normales de los vértices. (en el obj)

	// Recibe un string correspondiente a una línea del archivo obj y devuelve un Vector3D correspondiente al punto definido en el archivo obj.
	Vector3D parseObjLineToVector3D(const string& line);

	// Recibe un string correspondiente a una línea del archivo obj en la que sedefine una cara y devuelve el triángulo correspondiente.
	Triangle parseObjLineToTriangle(const string& line);

	// Recibe un objeto Triangle y devuelve otro cuyos vértices han sido modificados según el centro dle modelo. 
	// El centro del modelo ha se calcula a partir de los máximos y mínimos registrados después de leer todos los vértices incluidos en el archivo obj.
	Triangle center(Triangle triangle);
	
	// Recibe el vector asociado al último vértice leído del archivo y actualiza los valores máximo y mínimo para los ejes X, Y y Z.
	void calcBoundaries(Vector3D vertex);

public:

	// Constructor por defecto.
	ModelLoader() : maxX(0), maxY(0), maxZ(0), minX(0), minY(0), minZ(0), centered(true)
	{
		this->scale = 1.0;
	}
	
	// Este metodo recibe un string con la ruta del archivo obj. Lo convertiremos en un conjunto de triángulos que quedarán almacenados en Model.
	void LoadModel(const string& filePath);

	inline Model GetModel() { return this -> model; } 	// Devuelve el modelo generado a partir del archivo obj.
	inline float SetScale(float scaleToSet) { this->scale = scaleToSet; }
	inline float GetScale() { return this->scale; } 

	// recibe un objeto Triangle y devuelve otro cuyos vértices han sido modificados según el centro del modelo.
	// El centro del modelo se calcula a partir de los máximos y mínimos registradosdespués de leer todos los vértices incluidos en el archivo obj.
	//center 
	
	void Clear();

};

