#include "PlayerCursor.h"

PlayerCursor::PlayerCursor(Solid* modelArgument, const Board& board)
	: GameEntity (modelArgument, Vector3D(), Vector3D(1.4, 1.2, 0.1)), row(0), column(0), selectedPlant(PlantType::Sunflower) {
	this->MoveTo(2, 4, board); // empieza en el centro
}

void PlayerCursor::MoveTo(int newRow, int newColumn, const Board& board) {
	// Si la nueva posición se sale del tablero, no se mueve el cursor
	if (newRow < 0 || newRow >= board.GetRows()) { return; }
	if (newColumn < 0 || newColumn >= board.GetColumns()) { return; }
	
	// Cambiamos las celdas antiguas por las nuevas
	this->row = newRow;
	this->column = newColumn;

	// Calculamos el centro de la celda donde se sitúa el cursor
	Vector3D position = board.GetCellPosition(newRow, newColumn);
	position.SetZ(0.1); // Colocamos el cursor justo encima del tablero
	this->SetPosition(position);
}

string PlayerCursor::GetSelectedPlantName() const {
	if (this->selectedPlant == PlantType::Sunflower) { return "Girasol"; }
	if (this->selectedPlant == PlantType::Shooter) { return "Lanzaguisantes"; }
	return "Nuez";
}

void PlayerCursor::ProcessKeyPressed(unsigned char key, const Board& board) {
	// Controles con WASD
	if (key == 'W' || key == 'w') { // Movimiento hacia delantes
		this->MoveTo(this->row + 1, this->column, board);
	} 
	if (key == 'A' || key == 'a') { // Movimiento hacia la izquierda
		this->MoveTo(this->row, this->column - 1, board);
	}
	if (key == 'S' || key == 's') { // Movimiento hacia abajo
		this->MoveTo(this->row - 1, this->column, board);
	}
	if (key == 'D' || key == 'd') { // Movimiento hacia la derecha
		this->MoveTo(this->row, this->column + 1, board);
	}

	// Controles 1, 2 y 3 para seleccionar las plantas
	if (key == '1') {
		this->selectedPlant = PlantType::Sunflower;
	}
	if (key == '2') {
		this->selectedPlant = PlantType::Shooter;
	}
	if (key == '3') {
		this->selectedPlant = PlantType::Wall;
	}
	
}
