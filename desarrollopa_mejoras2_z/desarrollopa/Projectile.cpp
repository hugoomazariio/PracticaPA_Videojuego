#include "Projectile.h"

const float PROJECTILE_SPEED = 0.1f; //velocidad

Projectile::Projectile(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, //constructor
	int damageArgument, int rowArgument) //datos que recibe el projectile
	:GameEntity(modelArgument, positionArgument, sizeArgument), //los datos que guarda GameEntity
	damage(damageArgument), row(rowArgument) //guardamos el daño y la fila 
{
	this->SetSpeed(Vector3D(PROJECTILE_SPEED, 0, 0)); // ponemos la velocidad positiva en x pues se va a mover hacia la derecha 
}

void Projectile::Hit(Character& target) {
	if (this->CollidesWith(target)) { //si las dos cajas colisionan
		target.TakeDamage(this->damage); //restamos vida al zombie
		this->Deactivate(); //el guisante se gasta 
	}
}