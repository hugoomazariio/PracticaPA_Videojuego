#include "LevelScene.h"
#include "ProducerPlant.h"
#include "ShooterPlant.h"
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
	this->zombieModel = createBoxModel(0.8, 1.2, 0.8, Color(0.5, 0.5, 0.6, 1));
	this->coneZombieModel = createBoxModel(0.8, 1.2, 0.8, Color(0.7, 0.2, 0.2, 1));

	// Creamos un cuboide para la planta
	this->plantModel = createBoxModel(0.8, 0.8, 0.8, Color(0.3, 0.4, 0.7, 1));

	// Creamos un cubo para el proyectil
	this->projectileModel = createBoxModel(0.3, 0.3, 0.3, Color(0.7, 0.2, 0.2, 1));

	// DEPURACIÓN: un girasol en la fila 2, columna 0
	Vector3D position = this->board.GetCellPosition(2, 0); // Dónde va
	position.SetZ(0.5);

	Plant* sunflower = new ProducerPlant(this->plantModel, position, Vector3D(0.8, 0.8, 0.8), 100, 50, 2, 0, 25, 300); //La creamos

	this->plants.push_back(sunflower);           //A la lista: se dibuja y actúa
	this->board.PlacePlant(sunflower, 2, 0);     //Al tablero: ocupa su casilla

	// DEPURACIÓN: un lanzaguisantes en la fila 2, columna 1
	Vector3D shooterPosition = this->board.GetCellPosition(2, 1); // Dónde va
	shooterPosition.SetZ(0.5);

	Plant* shooter = new ShooterPlant(this->plantModel, shooterPosition, Vector3D(0.8, 0.8, 0.8), 100, 100, 2, 1, 20, 90); //La creamos

	this->plants.push_back(shooter);           //A la lista: se dibuja y actúa
	this->board.PlacePlant(shooter, 2, 1);     //Al tablero: ocupa su casilla
}

Solid* LevelScene::createBoxModel(float width, float height, float depth, Color color) {
	Cuboid* cuboid = new Cuboid();
	cuboid->SetLength(width);
	cuboid->SetHeight(height);
	cuboid->SetWidth(depth);
	cuboid->SetColor(color);

	return cuboid;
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
	delete this->coneZombieModel;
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

void LevelScene::spawnZombie(bool hasCone) {
	// Por defecto es un zombie normal
	Solid* model = this->zombieModel;
	int health = 100;

	if (hasCone) { // Si tiene cono, es un zombie con cono
		model = this->coneZombieModel;
		health = 200;
	}
	int row = 2;
	//int row = rand() % this->board.GetRows(); // Elegimos una fila al azar
	Vector3D position = this->board.GetCellPosition(row, 0); // Colocamos el zombie en la fila elegida
	position.SetX(this->GetBoundary().GetX()); // Colocamos el zombie a la derecha del tablero
	position.SetZ(0.5); // Lo colocamos encima de las celdas
	this->zombies.push_back(new Zombie(model, position, Vector3D(0.8, 1.2, 0.8), health, 20, row)); // Lo añadimos al vector
}

Plant* LevelScene::findPlantInFront(Zombie& zombie) {
	for (Plant* plant : this->plants) {
		if (zombie.CollidesWith(*plant)) { return plant; } // Si alguna planta colisiona con un zombie, se devuelve esa planta
	}

	return nullptr; // Sino, ninguna planta choca con un zombie
}

// -- CONTROL DE OLEADAS
void LevelScene::startNextWave() {
	this->currentWave++; // Cambiamos a la siguiente oleada
	this->wavePoints = 5 + 3 * (this->currentWave - 1); // Los puntos (nivel de dificultad) depende del número de oleada
	cout << "Wave: " << this->currentWave << "Points:" << this->wavePoints << endl;
}

void LevelScene::spawnRandomZombie() {
	bool hasCone = this->wavePoints >= 2 && rand() % 3 == 0; // Solo puede llevar cono si quedan puntos de oleada (cuesta 2); sale 1 de cada 3 veces
	this->spawnZombie(hasCone);

	if (hasCone) { this->wavePoints -= 2; }
	else { this->wavePoints -= 1; } // Los zombies normales cuentan un punto de oleada

	this->nextSpawnTime = 150 + rand() % 300; // Intervalo de zombies aleatorio; entre 2.5 y 7.5 segundos
}

void LevelScene::updateWaves(const float& time) {
	if (this->wavePoints > 0) { // Quedan zombies por salir
		this->zombieTimer += time; // Aumenta el contador

		if (this->zombieTimer >= this->nextSpawnTime) { // Si el timer del zombie es mayor al intervalo
			this->spawnRandomZombie(); // Se añade un zombie
			this->zombieTimer = 0; // Se reinicia el contador
		}
	} else if (this->zombies.empty() && this->currentWave < this->TOTAL_WAVES) { // Si ya no hay zombies pero todavía quedan oleadas
		this->startNextWave(); // Se inicia la nueva oleada
	}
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
	this->updateWaves(time); // Actualizamos las oleadas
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
	return (this->currentWave >= this->TOTAL_WAVES && this->wavePoints <= 0 && this->zombies.empty()); // Si es la última oleada, ya no hay más zombies por aparecer (no hay más puntos de oleada) y no quedan en el tablero, se gana
}

void LevelScene::checkGameOver() {
	// DEPURACIÓN: DE MOMENTO NO HAY ENDSCSENE
	if (this->hasLost()) { this->SetNextScene(new EndScene(false)); }
	else if (this->hasWon()) { this->SetNextScene(new EndScene(true)); }
}
