#pragma once
#include "Vector3D.h"

// Clase que describe el tablero de juego
class Board
{
	private:
		int nRows; // Número de filas del tablero
		int nColumns; // Número de columnas del tablero
		float cellWidth; // Ancho de columna
		float cellHeight; // Alto de columna

	public:
		// CONSTRUCTOR: Calcula las dimesiones de una celda del tablero
		Board(int numRows, int numCol, float boardWidth, float boardHeight) {
			this->nRows = numRows;
			this->nColumns = numCol;

			// Calculamos el tamaño de cada casilla del tablero
			float cellW = boardWidth / numCol;
			float cellH = boardHeight / numRows;

			this->cellWidth = cellW;
			this->cellHeight = cellH;
		}

		// GETTERS
		inline int GetRows() { return this->nRows; }
		inline int GetColumns() { return this->nColumns; }

		// Calcula la posición de la celda en el tablero
		Vector3D GetCellPosition(int row, int column) const;
};

