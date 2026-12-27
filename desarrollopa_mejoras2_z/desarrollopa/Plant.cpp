#include "Plant.h"

// Character guarda el modelo, la posición, el tamaño y la vida
Plant::Plant(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument,
	int costArgument, int rowArgument, int columnArgument)
	: Character(modelArgument, positionArgument, sizeArgument, healthArgument),
	cost(costArgument), row(rowArgument), column(columnArgument) {

}

// Una planta normal no tiene acción especial, solo aguanta
void Plant::Act(LevelScene& level, const float& time){
}


