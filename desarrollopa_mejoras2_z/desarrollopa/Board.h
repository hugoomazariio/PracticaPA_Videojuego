#pragma once
#include "Vector3D.h"
#include <vector>
//DEPURACIÓN #include "Plant.h"

using namespace std;

class Plant;

// Clase que describe el tablero de juego
class Board
{
	private:
		int nRows; // Número de filas del tablero
		int nColumns; // Número de columnas del tablero
		float cellWidth; // Ancho de columna
		float cellHeight; // Alto de columna
		vector<vector<Plant*>> cells; // Casillas del tablero: [fila][columna]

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
			this->cells = vector<vector<Plant*>>(numRows, vector<Plant*>(numCol, nullptr));
		}

		// GETTERS
		inline int GetRows() { return this->nRows; }
		inline int GetColumns() { return this->nColumns; }
		inline float GetCellWidth() const { return this->cellWidth; }
		inline float GetCellHeight() const { return this->cellHeight; }
				
		Vector3D GetCellPosition(int row, int column) const; // Calcula la posición de la celda en el tablero
		bool IsCellFree(int row, int column) const; // Indica si la celda está libre (no hay planta)
		Plant* GetPlant(int row, int column) const; // Devuelve una planta en la celda
		void PlacePlant(Plant* plantToPlace, int row, int column); // Coloca la planta en la celda
		void RemovePlant(int row, int column); // Quita la planta de la celda
};

