#pragma once
#include "Plant.h"

// Planta que da soles cada cierto tiempo (el girasol). Hereda de Plant
class ProducerPlant : public Plant
{
	private:

		int sunAmount;	// Soles que da cada vez
		float interval; // Cada cuánto tiempo los da
		float timer;	// Tiempo pasado desde la última vez
	public:

		// CONSTRUCTOR
		ProducerPlant(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument,
			int costArgument, int rowArgument, int columnArgument,
			int sunAmountArgument, float intervalArgument);

		// Redefine la acción de Plant
		void Act(LevelScene& level, const float& time) override; // Override indica que sustiture el Act vacío de Plant.
		
};

