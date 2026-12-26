#include "LevelScene.h"

LevelScene::LevelScene() : GameScene(), board(5, 9, this->GetBoundary().GetX(), this->GetBoundary().GetY()) {
	this->createLawn();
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
	cout << "Sale un zombie en la fila " << row << endl;
	this->zombiesToSpawn--; 
}

void LevelScene::Render(){
	GameScene::Render(); // Llamada a la clase base
	// Dibujado de plantas, zombies y guisantes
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
}