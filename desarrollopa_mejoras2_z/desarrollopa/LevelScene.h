#pragma once
#include "GameScene.h"
#include "Board.h"

// Clase que describe la pantalla del nivel de juego. Hereda de GameScene
class LevelScene : public GameScene
{
	private:
		const int ZOMBIE_INTERVAL = 300;

		Board board; // La escena de juego tiene un tablero

		// Elementos de juego
		int suns = 150; // Cantidad de soles

		float zombieTimer = 0; // Contador para el Update 
		int zombiesToSpawn = 10; // Zombies que quedan por salir para ganar la partida

		void createLawn(); // Crea las casillas del cesped
		void spawnZombie(); // Añade un zombie al tablero de juego

	public:
		// CONSTRUCTOR
		LevelScene();

		// GETTERS
		inline int GetSuns() { return this->suns; }

		void AddSuns(int amount); // Añade una cantidad de soles
		bool SpendSuns(int cost); // Resta una cantidad de soles cuando se gastan

		void Render() override;
		void Update(const float& time) override;
};

