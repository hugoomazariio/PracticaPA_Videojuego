#include "Character.h"

// GameEntity guarda el modelo, la posición y el tamaño. Aquí solo la vida
Character::Character(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument)
	: GameEntity(modelArgument, positionArgument, sizeArgument), health(healthArgument)
{
}

void Character::TakeDamage(int damage) {
	// Un personaje ya muerto no recibe más daño, y un daño negativo no cura
	if (!this->IsActive() || damage <= 0) {
		return;
	}

	this->health -= damage; // Restamos el daño

	if (this->health <= 0) { // Si se ha quedado sin vida
		this->health = 0; // La vida nunca queda en negativo (la dejamos en cero)
		this->Die();
	}
}

	void Character::Die(){
		this->Deactivate(); // La partida lo quitará al ver que no está activo
	}