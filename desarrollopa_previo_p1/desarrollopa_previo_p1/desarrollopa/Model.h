#pragma once
#include "Solid.h"
#include <vector>
#include "Triangle.h"

using namespace std;
class Model : public Solid
{
private:
	vector<Triangle> triangles;
	// Aqui guardamos instancias de la clase Triangulos. Podríamos usar punteros pero vamos a usar el propio objeto tal cual

public:
	Model() {}

	void AddTriangle(Triangle triangle);
	void Clear();
	void PaintColor(Color color);              
	void SetColor(Color colorToSet) override;  // sobrescribe el de Solid 
	void Render();
	

};

