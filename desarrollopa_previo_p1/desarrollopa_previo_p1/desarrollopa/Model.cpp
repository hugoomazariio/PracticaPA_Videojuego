#include "Model.h"


void Model::AddTriangle(Triangle triangleToAdd)
{
	this->triangles.push_back(triangleToAdd);
}

void Model::Clear() // Limpieza del vector
{
	this->triangles.clear();
}

// Recorre todos los triángulos del modelo y pinta sus tres vértices del mismo color

void Model::SetColor(Color colorToSet) {
	this->PaintColor(colorToSet);
}

// Pinta los tres vértices de todos los triángulos del modelo con el mismo color
void Model::PaintColor(Color color)
{
	// Triangle& = referencia, para modificar el triángulo real y no una copia
	for (Triangle& triangle : this->triangles)
	{
		triangle.SetColor0(color);   // vértice 1
		triangle.SetColor1(color);   // vértice 2
		triangle.SetColor2(color);   // vértice 3
	}
}

void Model::Render() // Traslacion y orientacion. Luego tenemos el render del triangulo
{
	glPopMatrix();

	glTranslatef(this->GetPosition().GetX(), this->GetPosition().GetY(), this->GetPosition().GetZ());
	//glColor4f(this->GetColor().GetRed(), this->GetColor().GetGreen(), this->GetColor().GetBlue(), this->GetColor().GetAlpha());
	glRotatef(this->GetOrientation().GetX(), 1.0, 0.0, 0.0);
	glRotatef(this->GetOrientation().GetY(), 0.0, 1.0, 0.0);
	glRotatef(this->GetOrientation().GetZ(), 0.0, 0.0, 1.0);

	for (Triangle triangle : this->triangles)
	{
		triangle.Render();
	}

	glPopMatrix();
}