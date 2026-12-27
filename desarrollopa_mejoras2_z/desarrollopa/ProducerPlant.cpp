#include "ProducerPlant.h"
#include "LevelScene.h"

// Plant guarda todo lo comín. El contador empieza en cero
ProducerPlant::ProducerPlant(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument,
	int costArgument, int rowArgument, int columnArgument,
	int sunAmountArgument, float intervalArgument)
	: Plant(modelArgument, positionArgument, sizeArgument, healthArgument, costArgument, rowArgument, columnArgument),
	sunAmount(sunAmountArgument), interval(intervalArgument), timer(0) {
}

void ProducerPlant::Act(LevelScene& level, const float& time) {
	// Una planta muerta ya no produce
	if (!this->IsActive()) {
		return;
	}

	this->timer += time; // Acumulamos el tiempo

	if (this->timer >= this->interval) { // Ya toca dar soles
		level.AddSuns(this->sunAmount);
		this->timer = 0; // Volvemos a empezar la cuenta
	}
}