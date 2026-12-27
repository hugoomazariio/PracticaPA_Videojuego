#pragma once
#include "Character.h"

class LevelScene; // Solo avisamos de que existe, así no hace falta incluir su .h
				  // Plant necesita nombrar la partida, porque el girasol le sumará 
				  // soles y el lanzaguisantes le pedirá un guisante

// Planta colocada en una casilla del tablero. Hereda de Character.
// La nuez es un objeto de esta clase con mucha vida.
class Plant : public Character
{
	private: 
		int cost;	// Soles que cuesta plantarla
		int row;	// Fila de su casilla
		int column;	// Columna de su casilla 


	public: 
		// CONSTRUCTOR
		Plant(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument, int healthArgument,
			int costArgument, int rowArgument, int columnArgument);

		// Métodos de acceso 
		inline int GetCost(){ return this->cost; }		// Devuelve el coste
		inline int GetRow() { return this->row; }		// Devuelve la fila
		inline int GetColumn() { return this->column; }	// Devuelve la columna

		// La partida la llamará en cada actulización.
		// Aquí no hace nada; ShooterPlant y ProducerPlant la redefinen
		virtual void Act(LevelScene& level, const float& time);
};

