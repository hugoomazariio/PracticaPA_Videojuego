#pragma once
#include "GameEntity.h"
#include "Board.h"
#include <string>

// Las plantas que se pueden elegir
enum class PlantType { Sunflower, Shooter, Wall };

// Describe el cursor con el que se juega
class PlayerCursor : public GameEntity
{
	private:
		int row;
		int column;
		PlantType selectedPlant;

		void MoveTo(int newRow, int newColumn, const Board& board);

	public:
		// CONSTRUCTOR
		PlayerCursor(Solid* modelArgument, const Board& board);

		// GETTERS
		inline int GetRow() { return this->row; }
		inline int GetColumn() { return this->column; }
		inline PlantType GetSelectedPlant() { return this->selectedPlant; }
		string GetSelectedPlantName() const;

		void ProcessKeyPressed(unsigned char key, const Board& board);
};

