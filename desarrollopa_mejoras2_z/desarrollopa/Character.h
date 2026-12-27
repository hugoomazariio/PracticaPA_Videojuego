#pragma once
#include "GameEntity.h"

// Entiedad con vida: la base de plantas y zombis.
// Hereda de GameEntity: ya tiene modelo, tamaño, colisiones y estado activo.
class Character : public GameEntity
{
	private:
		int health; // Vida que le queda

	protected:
		// Morir: solo lo usan esta clase y sus hijas
		void Die();

	public:
		// CONSTRUCTOR
		Character(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument);

		// Métodos de acceso
		inline int GetHealth() { return this->health; } // Devuelve la vida

		// Resta vida y, si llega a cero, muere
		void TakeDamage(int damage); // Recibe daño
};

