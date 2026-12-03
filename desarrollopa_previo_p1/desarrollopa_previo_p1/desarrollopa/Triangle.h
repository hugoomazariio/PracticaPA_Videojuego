#pragma once
#include "Solid.h"
#include <GL/glut.h>
class Triangle : public Solid
{

private:
	Vector3D vertex0;
	Vector3D vertex1;
	Vector3D vertex2;

	// Esto en la práctica no se va a dar, pero está bien verlo. Vamos a dar color a los vértices.
	Color color0;
	Color color1;
	Color color2;

	// Se va a añadir para poder recoger la información en el obj. Este es el vector perpendicular de cada vértice.
	Vector3D normal0;
	Vector3D normal1;
	Vector3D normal2;

public:

	// Constructor con elementos por defecto
	Triangle( // Nos interesa que el orden en las propiedades sea así
		Vector3D vertex0Argument = Vector3D(),
		Vector3D vertex1Argument = Vector3D(),
		Vector3D vertex2Argument = Vector3D(),
		Vector3D normal0Argument = Vector3D(),
		Vector3D normal1Argument = Vector3D(),
		Vector3D normal2Argument = Vector3D(),
		Color color0Argument = Color(1.0, 0.0, 0.0, 1.0),
		Color color1Argument = Color(0.0, 1.0, 0.0, 1.0),
		Color color2Argument = Color(0.0, 0.0, 1.0, 1.0)
	) : vertex0(vertex0Argument),
		vertex1(vertex1Argument),
		vertex2(vertex2Argument),
		normal0(normal0Argument),
		normal1(normal1Argument),
		normal2(normal2Argument),
		color0(color0Argument),
		color1(color1Argument),
		color2(color2Argument) 
	{}

	inline Vector3D GetVertex0() { return this->vertex0; }
	inline Vector3D GetVertex1() { return this->vertex1; }
	inline Vector3D GetVertex2() { return this->vertex2; }
	inline Vector3D GetNormal0() { return this->normal0; }
	inline Vector3D GetNormal1() { return this->normal1; }
	inline Vector3D GetNormal2() { return this->normal2; }
	inline Color GetColor0() { return this->color0; }
	inline Color GetColor1() { return this->color1; }
	inline Color GetColor2() { return this->color2; }

	inline void SetVertex0(Vector3D vertexToSet) { this->vertex0 = vertexToSet; }
	inline void SetVertex1(Vector3D vertexToSet) { this->vertex1 = vertexToSet; }
	inline void SetVertex2(Vector3D vertexToSet) { this->vertex2 = vertexToSet; }
	inline void SetNormal0(Vector3D normalToSet) { this->normal0 = normalToSet; }
	inline void SetNormal1(Vector3D normalToSet) { this->normal1 = normalToSet; }
	inline void SetNormal2(Vector3D normalToSet) { this->normal2 = normalToSet; }
	inline void SetColor0(Color colorToSet) { this->color0 = colorToSet; }
	inline void SetColor1(Color colorToSet) { this->color1 = colorToSet; }
	inline void SetColor2(Color colorToSet) { this->color2 = colorToSet; }


	void Render();

};

