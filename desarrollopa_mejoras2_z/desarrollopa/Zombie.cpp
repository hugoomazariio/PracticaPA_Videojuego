#include "Zombie.h"

const float ZOMBIE_SPEED = 0.005f; //velocidad del zombie
const int BITE_WAIT = 60; //actualizaciones entre mordiscos 


Zombie::Zombie(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, //Constructor del zombie
	int healthArgument, int damageArgument, int rowArgument) //el resto de datos que recibe zombie
	:Character(modelArgument, positionArgument, sizeArgument, healthArgument), //datos que guarda Character
	row(rowArgument), damage(damageArgument), biteCounter(0) // guardamos la fila y el daño, además el contador de mordiscos empieza en 0
{
	this->Walk(); //en cuanto aparece empieza a caminar
}

void Zombie::Walk() { 
	this->SetSpeed(Vector3D(-ZOMBIE_SPEED, 0, 0)); //ponemos velocidad negativa en x ya que va hacia la izquierda
	this->biteCounter = 0; //cuando se pone a caminar el contador volver a ponerse en 0 
}

void Zombie::Bite(Character& target) {
	this->SetSpeed(Vector3D(0, 0, 0)); //el zombie se queda quieto
	this->biteCounter++; //sumamos uno al contador

	if (this->biteCounter >= BITE_WAIT) { //si el zombie ya ha esperado más que el valor de BITE_WAIT
		target.TakeDamage(this->damage); //restamos vida a la planta
		this->biteCounter = 0; //ponemos el contador a 0
	}
}