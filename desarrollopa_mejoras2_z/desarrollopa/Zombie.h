#pragma once
#include "Character.h"

class Zombie : public Character //zombie hereda de Character
{
private:
	int row; //es la fila por donde camina
	int damage; //la vida que quita en cada mordisco
	int biteCounter; //lo que lleva esperando para morder a las plantas 

public:
	//constructor con el dibujo, posicion ,tamaño, vida, daño y fila 
	Zombie(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument, int damageArgument, int rowArgument);

	inline int GetRow() {
		return this->row;//devuelve la fila 
	}

	void Walk();//camina hacia la casa
	void Bite(Character& target); //para y muerde a la planta
};

