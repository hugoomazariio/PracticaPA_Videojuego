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