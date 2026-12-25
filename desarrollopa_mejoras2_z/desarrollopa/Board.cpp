#include "Board.h"

Vector3D Board::GetCellPosition(int row, int column) const{
	Vector3D cellPos = Vector3D(0.0);
	
	// Calculamos donde está el centro de la celda 
	float centreX = this->cellWidth/2 + this->cellWidth * column;
	float centreY = this->cellHeight/2 + this->cellHeight * row;

	cellPos.SetX(centreX);
	cellPos.SetY(centreY);

	return cellPos;
}

bool Board::IsCellFree(int row, int column) const{
	return (this->cells[row][column] == nullptr) ;
}

Plant* Board::GetPlant(int row, int column) const{
	return this->cells[row][column];
}

void Board::PlacePlant(Plant* plantToPlace, int row, int column){
	if (IsCellFree(row, column)) {
		this->cells[row][column] = plantToPlace;
	}
}

void Board::RemovePlant(int row, int column) {
	this->cells[row][column] = nullptr;
}