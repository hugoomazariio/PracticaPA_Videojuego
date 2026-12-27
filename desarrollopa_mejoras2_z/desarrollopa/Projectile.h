#pragma once
#include "Character.h"

class Projectile : public GameEntity //hereda de GameEntity
{
private:

	int damage; // la vida que quita al golpear
	int row;//la fila en la que está

public:
	//Constructor de projectile, dibujo, posicion, tamaño, daño y fila 
	Projectile(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int damageArgument, int rowArgument); 

	inline int GetRow() {
		return this->row; //devuelve la fila 
	}

	void Hit(Character& target); //hace daño al objetivo al golpearlo

};

