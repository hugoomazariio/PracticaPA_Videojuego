#include "Solid.h"

void Solid::Update()
{
	this->position = this->position + this->speed;
	this->orientation = this->orientation + this->orientationSpeed;
}

// Implementación que antes estaba inline
void Solid::SetColor(Color colorToSet) {
	this->color = colorToSet;
}