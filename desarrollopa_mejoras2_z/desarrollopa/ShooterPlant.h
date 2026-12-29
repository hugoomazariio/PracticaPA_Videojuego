#pragma once
#include "Plant.h"

// Planta que dispara si hay un zombi en su fila. Hereda de Plant
class ShooterPlant : public Plant
{
	private:
		int damage;		// Vida que quita cada guisante
		float interval;	// Tiempo mínimo entre dos disparos
		float timer;	// Tiempo pasado desde el último disparo.
	public:
		// CONSTRUCTOR
		ShooterPlant(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument,
			int costArgument, int rowArgument, int columnArgument,
			int damageArgument, float intervalArgument);

		// Redifine la acción de Plant
		void Act(LevelScene& level, const float& time) override;

};

