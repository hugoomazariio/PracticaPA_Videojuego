#pragma once
#include "GameScene.h"
#include "Board.h"
#include "GameEntity.h"
#include "Zombie.h"
#include "Plant.h"
#include "Projectile.h"
#include "PlayerCursor.h"
#include "GameInterface.h"
#include <vector>

// Clase que describe la pantalla del nivel de juego. Hereda de GameScene
class LevelScene : public GameScene
{
	private:
		const int TOTAL_WAVES = 3; 

		Board board; // La escena de juego tiene un tablero

		// Elementos de juego
		vector<Plant*> plants; // Vector de plantas en el nivel
		vector<Zombie*> zombies; // Vector de zombies en el nivel
		vector<Projectile*> projectiles; // Vector de proyectiles en el nivel
		Solid* zombieModel; // modelo del zombie normal
		Solid* coneZombieModel; // Modelo de zombie con cono
		Solid* projectileModel; // modelo de proyectil
		Solid* sunflowerModel; // modelo de la planta girasol
		Solid* shooterModel; // modelo de la planta lanzaguisantes
		Solid* wallModel; // modelo de la planta nuez
		float zombieTimer = 0; // Contador para el Update 
		int suns = 150; // Cantidad de soles

		// Control de oleadas
		int currentWave = 0; // Oleada actual
		int wavePoints = 0; // Puntos que determinan la dificultad de la oleada
		float nextSpawnTime = 300; // Cuanto falta para el siguiente zombie

		// Manejo de teclado
		PlayerCursor* cursor;
		Solid* cursorModel;

		// Interfaz
		GameInterface gameInterface; // Interfaz del juego

		// Métodos
		void createLawn(); // Crea las casillas del cesped
		void spawnZombie(bool hasCone); // Añade un zombie de un tipo (con cono o sin cono) al tablero de juego
		Plant* findPlantInFront(Zombie& zombie); // Encuentra la planta que el zombie tiene delante
		void updateZombies(const float& time); // Decide si cada zombie muere o camina
		void updateProjectiles(const float& time); // Decide que sucede con cada proyectil
		void removeDead(); // Elimina lo que ha muerto

		bool hasLost(); // Indica si se ha perdido la partida
		bool hasWon(); // Indica si se ha ganado la partida
		void checkGameOver(); // Comprueba las condiciones de victoria y derrota

		void startNextWave(); // Empieza la nueva oleada
		void spawnRandomZombie(); // Añade un zombie de tipo aleatorio a la oleada, en función de la dificultad
		void updateWaves(const float& time); // Actualización de la oleada

		Solid* loadModel(const string& fileName); // Carga un .obj con sus colores
		Solid* createBoxModel(float width, float height, float depth, Color color); // Crea un cuboide

		Plant* createPlant(PlantType type, int row, int column); // fabrica la planta elegida
		void placeSelectedPlant();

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

