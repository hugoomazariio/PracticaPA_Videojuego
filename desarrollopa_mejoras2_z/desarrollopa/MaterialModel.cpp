#include "MaterialModel.h"
#include <iostream>

// Esta clase representa un modelo 3D compuesto por triángulos con materiales. 
// Hereda de la clase Solid, lo que le permite tener propiedades como posición, 
// color y orientación en el espacio 3D. La clase mantiene una lista de triángulos de material y proporciona métodos
// para agregar triángulos, renderizar el modelo y limpiar la lista de triángulos.

// Constructor
void MaterialModel::AddMaterialTriangle(MaterialTriangle triangle)
{
	this->triangles.push_back(triangle);
}
void MaterialModel::Render()
{
	glPushMatrix();
	glTranslatef(GetPosition().GetX(), GetPosition().GetY(), GetPosition().GetZ());
	glColor3f(GetColor().GetRed(), GetColor().GetGreen(), GetColor().GetBlue());
	glRotatef(GetOrientation().GetX(), 1.0, 0.0, 0.0);
	glRotatef(GetOrientation().GetY(), 0.0, 1.0, 0.0);
	glRotatef(GetOrientation().GetZ(), 0.0, 0.0, 1.0);
	for (MaterialTriangle& triangle : this->triangles)
	{
		triangle.Render();
	}
	glPopMatrix();
}

void MaterialModel::Clear()
{
	this->triangles.clear();
}