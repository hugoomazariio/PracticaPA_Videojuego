#include "ShooterPlant.h"
#include "LevelScene.h"

// Plant guarda todo lo común. El contador empieza en cero
ShooterPlant::ShooterPlant(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument,
	int costArgument, int rowArgument, int columnArgument,
	int damageArgument, float intervalArgument)
	: Plant(modelArgument, positionArgument, sizeArgument, healthArgument, costArgument, rowArgument, columnArgument),
	damage(damageArgument), interval(intervalArgument), timer(0){

	}

void ShooterPlant::Act(LevelScene& level, const float& time) {
	// Una planta muerta ya no dispara
	if (!this->IsActive()) {
		return;
	}

	this->timer += time; // Acumulamos el tiempo

	// Dispara solo si ya ha recargado y hay un zombi en su fila
	if (this->timer >= this->interval && level.HasZombieInRow(this->GetRow())) {
		level.AddProjectile(this->GetPosition(), this->damage, this->GetRow()); // El guisante sale desde la planta
		this->timer = 0; // Empieza a recargar
	}
}