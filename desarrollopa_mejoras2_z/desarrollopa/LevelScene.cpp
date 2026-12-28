#include "LevelScene.h"
#include "ProducerPlant.h"

LevelScene::LevelScene() : GameScene(), board(5, 9, this->GetBoundary().GetX(), this->GetBoundary().GetY()) {
	this->createLawn();

	// Creamos un cuboide para el zombie
	Cuboid* zombieCuboid = new Cuboid();
	zombieCuboid->SetLength(0.8);
	zombieCuboid->SetHeight(1.2);
	zombieCuboid->SetWidth(0.8);
	zombieCuboid->SetColor(Color(0.5, 0.5, 0.6, 1));
	this->zombieModel = zombieCuboid;

	// Creamos un cuboide para la planta
	Cuboid* plantCuboid = new Cuboid();
	plantCuboid->SetLength(0.8);
	plantCuboid->SetHeight(0.8);
	plantCuboid->SetWidth(0.8);
	plantCuboid->SetColor(Color(0.3, 0.4, 0.7, 1));
	this->plantModel = plantCuboid;

	// DEPURACIÓN: un girasol en la fila 2, columna 0
	Vector3D position = this->board.GetCellPosition(2, 0); // 1. Dónde va
	position.SetZ(0.5);

	Plant* sunflower = new ProducerPlant(this->plantModel, position, Vector3D(0.8, 0.8, 0.8), 100, 50, 2, 0, 25, 300); // 2. La creamos

	this->plants.push_back(sunflower);           // 3. A la lista: se dibuja y actúa
	this->board.PlacePlant(sunflower, 2, 0);     // 4. Al tablero: ocupa su casilla
}

LevelScene::~LevelScene() {
	for (Zombie* zombie : this->zombies) { // Eliminamos todos los zombies del vector
		delete zombie;
	}

	for (Plant* plant : this->plants) { // Eliminamos todos los zombies del vector
		delete plant;
	}

	// Eliminamos los vectores
	delete this->zombieModel;
	delete this->plantModel;
}

void LevelScene::createLawn() {
	for (int row = 0; row < this->board.GetRows(); row++) { // Recorremos las filas
		for (int column = 0; column < this->board.GetColumns(); column++) { // Recorremos las columnas
			Cuboid* cell = new Cuboid(); // Creamos una celda
			cell->SetLength(this->board.GetCellWidth());
			cell->SetHeight(this->board.GetCellHeight());
			cell->SetWidth(0.1);
			cell->SetPosition(this->board.GetCellPosition(row, column)); // Colocamos una celda en la posición de fila y columna

			if ((row + column) % 2 == 0) { // Lo pintamos de verde. Las casillas pares tienen un color más claro
				cell->SetColor(Color(0.5, 0.7, 0.4, 1.0));
			} else {
				cell->SetColor(Color(0.3, 0.6, 0.3, 1));
			}

			this->AddGameObject(cell);
		}
	}
}

void LevelScene::AddSuns(int amount) {
	this->suns += amount;
}

bool LevelScene::SpendSuns(int cost) {
	if (cost <= this->suns) { // Comprueba que se puede realizar el gasto
		this->suns -= cost;
		return true;
	}
	return false;
}

void LevelScene::spawnZombie() {
	int row = rand() % this->board.GetRows(); // Elegimos una fila al azar
	
	Vector3D position = this->board.GetCellPosition(row, 0); // Colocamos el zombie en la fila elegida
	position.SetX(this->GetBoundary().GetX()); // Colocamos el zombie a la derecha del tablero
	position.SetZ(0.5); // Lo colocamos encima de las celdas
	this->zombies.push_back(new Zombie(this->zombieModel, position, Vector3D(0.8, 1.2, 0.8), 100, 20, row)); // Lo añadimos al vector

	this->zombiesToSpawn--; 
}

void LevelScene::Render(){
	GameScene::Render(); // Llamada a la clase base

	// Dibujado de plantas, zombies y guisantes
	for (Zombie* zombie : this->zombies) { // Llamamos al método Render de todos los zombies del vector
		zombie->Render();
	}

	for (Plant* plant : this->plants) { // Llamamos al método Render de todas las plantas del vector
		plant->Render();
	}
}

void LevelScene::Update(const float& time){
	GameScene::Update(time); // Llamada a la clase base

	// Actualización del plantas, zombies y guisantes
	if (this->zombiesToSpawn > 0) { // Si quedan zombies por invocar
		this->zombieTimer += time; // Actualizamos el timer
		if (this->zombieTimer > this->ZOMBIE_INTERVAL) {
			this->spawnZombie(); // Añadimos un nuevo zombie
			this->zombieTimer = 0; // Reiniciamos el contador
		}
	}

	for (Zombie* zombie : this->zombies) { // Llamamos al método Update de todos los zombies del vector
		zombie->Update(time, this->GetGravity());
	}

	for (Plant* plant : this->plants) { // Llamamos al método Render de todas las plantas del vector
		plant->Act(*this, time);
	}
}