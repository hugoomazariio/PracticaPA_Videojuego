#pragma once
#include "GameScene.h"
#include "Board.h"
#include "GameEntity.h"
#include "Zombie.h"
#include "Plant.h"
#include "Projectile.h"
#include <vector>

// Clase que describe la pantalla del nivel de juego. Hereda de GameScene
class LevelScene : public GameScene
{
	private:
		const int ZOMBIE_INTERVAL = 300;

		Board board; // La escena de juego tiene un tablero

		// Elementos de juego
		vector<Plant*> plants; // Vector de plantas en el nivel
		vector<Zombie*> zombies; // Vector de zombies en el nivel
		vector<Projectile*> projectiles; // Vector de proyectiles en el nivel
		Solid* zombieModel; // modelo del zombie; el mismo para todos
		Solid* projectileModel;
		Solid* plantModel; // modelo de la planta
		int suns = 150; // Cantidad de soles

		float zombieTimer = 0; // Contador para el Update 
		int zombiesToSpawn = 10; // Zombies que quedan por salir para ganar la partida

		// Métodos
		void createLawn(); // Crea las casillas del cesped
		void spawnZombie(); // Añade un zombie al tablero de juego
		Plant* findPlantInFront(Zombie& zombie); // Encuentra la planta que el zombie tiene delante
		void updateZombies(const float& time); // Decide si cada zombie muere o camina
		void updateProjectiles(const float& time); // Decide que sucede con cada proyectil
		void removeDead(); // Elimina lo que ha muerto

		bool hasLost(); // Indica si se ha perdido la partida
		bool hasWon(); // Indica si se ha ganado la partida
		void checkGameOver(); // Comprueba las condiciones de victoria y derrota

	public:
		// CONSTRUCTOR
		LevelScene();

		// DESTRUCTOR
		~LevelScene();

		// GETTERS
		inline int GetSuns() { return this->suns; }

		// Métodos auxiliares para otras clases
		void AddSuns(int amount); // Añade una cantidad de soles
		bool SpendSuns(int cost); // Resta una cantidad de soles cuando se gastan

		void AddProjectile(Vector3D position, int damage, int row); // Añade el proyectil al tablero
		bool HasZombieInRow(int row); // Detecta si hay algún zombie en la celda donde está el poryectil

		void Render() override;
		void Update(const float& time) override;
		void ProcessKeyPressed(unsigned char key, int px, int py) override;

};

