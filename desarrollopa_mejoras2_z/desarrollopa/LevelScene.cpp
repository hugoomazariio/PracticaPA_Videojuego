#include "LevelScene.h"
#include "ProducerPlant.h"
#include "Cube.h"

#include "Text.h"

// DEPURACION
class EndScene : public GameScene // DEPURACIÓN: hasta que esté la de P4
{
public:
	EndScene(bool won)
	{
		Text* text = new Text(won ? "Has ganado" : "Has perdido");
		text->SetPosition(Vector3D(5, 4, 0));
		text->SetColor(Color(0, 0, 0, 1));
		this->AddGameObject(text);
	}
};



// -- CONSTRUCTOR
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

	// Creamos un cubo para el proyectil
	Cube* projectileCube = new Cube();
	projectileCube->SetSize(0.3);
	projectileCube->SetColor(Color(0.7, 0.2, 0.2, 1));
	this->projectileModel = projectileCube;

	// DEPURACIÓN: un girasol en la fila 2, columna 0
	Vector3D position = this->board.GetCellPosition(2, 0); // Dónde va
	position.SetZ(0.5);

	Plant* sunflower = new ProducerPlant(this->plantModel, position, Vector3D(0.8, 0.8, 0.8), 100, 50, 2, 0, 25, 300); //La creamos

	this->plants.push_back(sunflower);           //A la lista: se dibuja y actúa
	this->board.PlacePlant(sunflower, 2, 0);     //Al tablero: ocupa su casilla
}


// -- DESTRUCTOR
LevelScene::~LevelScene() {
	for (Zombie* zombie : this->zombies) { // Eliminamos todos los zombies del vector
		delete zombie;
	}

	for (Plant* plant : this->plants) { // Ídem para los zombies
		delete plant;
	}

	for (Projectile* projectile : this->projectiles) { // Ídem para los proyectiles
		delete projectile;
	}

	// Eliminamos los modelos
	delete this->zombieModel;
	delete this->plantModel;
	delete this->projectileModel;
}

// -- CREACIÓN DE TABLERO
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

// -- MÉTODOS DE OBJETOS DE JUEGO (plantas, zombies y proyectiles)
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

void LevelScene::AddProjectile(Vector3D position, int damage, int row) {
	this->projectiles.push_back(new Projectile(this->projectileModel, position, Vector3D(0.3, 0.3, 0.3), damage, row));
}

bool LevelScene::HasZombieInRow(int row) {
	for (Zombie* zombie : this->zombies) {
		if (zombie->GetRow() == row) { return true; } // Si la fila del proyectil coincide con la fila de un zombie, pueden colisionar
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

Plant* LevelScene::findPlantInFront(Zombie& zombie) {
	for (Plant* plant : this->plants) {
		if (zombie.CollidesWith(*plant)) { return plant; } // Si alguna planta colisiona con un zombie, se devuelve esa planta
	}

	return nullptr; // Sino, ninguna planta choca con un zombie
}

// -- MÉTODOS DE ACTUALIZACIÓN Y DIBUJADO
void LevelScene::updateZombies(const float& time) {
	for (Zombie* zombie : this->zombies) {
		Plant* plant = this->findPlantInFront(*zombie);
		if (plant != nullptr) { zombie->Bite(*plant); } // Si se detecta colisión con una planta, el zombie la muerde
		else { zombie->Walk(); } // Si no se detecta colisión, el zombie sigue caminando

		zombie->Update(time, this->GetGravity());
	}
}

void LevelScene::updateProjectiles(const float& time) {
	for (Projectile* projectile : this->projectiles) {
		projectile->Update(time, this->GetGravity()); // Avanza

		for (Zombie* zombie : this->zombies) {
			projectile->Hit(*zombie); // Si choca, hace daño y se desactiva
		}

		if (projectile->GetPosition().GetX() > this->GetBoundary().GetX()) { // Si el proyectil ha salido del tablero, se elimina
			projectile->Deactivate();
		}
	}
}

void LevelScene::removeDead() {
	for (int i = (int)this->plants.size() - 1; i >= 0; i--) { // Recorremos el vector de plantas AL REVÉS
		Plant* plant = this->plants[i];
		if (!plant->IsActive()) { // Si la planta no está activa
			this->board.RemovePlant(plant->GetRow(), plant->GetColumn()); // Libera la casilla
			delete plant; // Borra la planta
			this->plants.erase(this->plants.begin() + i); // Se saca la planta de la lista
		}
	}

	for (int i = (int)this->zombies.size() - 1; i >= 0; i--) { // Ídem para el vector de zombies
		Zombie* zombie = this->zombies[i];
		if (!zombie->IsActive()) {
			// Los zombies no ocupan celdas del tablero; caminan constantemente
			delete zombie;
			this->zombies.erase(this->zombies.begin() + i);
		}
	}

	for (int i = (int)this->projectiles.size() - 1; i >= 0; i--) { // Ídem para el vector de proyectiles
		Projectile* projectile = this->projectiles[i];
		if (!projectile->IsActive()) {
			// Los proyectiles no ocupan celdas del tablero; avanzan constantemente
			delete projectile;
			this->projectiles.erase(this->projectiles.begin() + i);
		}
	}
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

	for (Projectile* projectile : this->projectiles) { // Llamamos al método Render de tods los projectiles del vector
		projectile->Render();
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

	this->updateZombies(time); // Bucle de actualización de los zombies

	for (Plant* plant : this->plants) { // Llamamos al método Render de todas las plantas del vector
		plant->Act(*this, time);
	}
	this->updateProjectiles(time);
	this->removeDead();

	this->checkGameOver();
}


// -- LÓGICA DE TECLADO
void LevelScene::ProcessKeyPressed(unsigned char key, int px, int py) {
	if(key == 'G' || key == 'g') {
		Vector3D position = this->board.GetCellPosition(2, 0);
		position.SetZ(0.5);
		this->AddProjectile(position, 20, 2);
	}
}

// -- LÓGICA DE VICTORIA Y DERROTA
bool LevelScene::hasLost() {
	for (Zombie* zombie : this->zombies) {
		if (zombie->GetPosition().GetX() < 0) { return true; } //Si algún zombie ha llegado a la casa (se ha salido del tablero) se ha perdido
	}
	return false;
}

bool LevelScene::hasWon() {
	return (zombiesToSpawn <= 0 && this->zombies.empty()); // Si ya no hay más zombies por aparecer y no quedan en el tablero, se gana
}

void LevelScene::checkGameOver() {
	// DEPURACIÓN: DE MOMENTO NO HAY ENDSCSENE
	if (this->hasLost()) { this->SetNextScene(new EndScene(false)); }
	else if (this->hasWon()) { this->SetNextScene(new EndScene(true)); }
}
