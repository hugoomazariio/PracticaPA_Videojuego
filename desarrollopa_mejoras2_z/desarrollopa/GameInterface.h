#pragma once
#include "Text.h"

// Muestra la interfaz de juego
class GameInterface
{
	private:
		Text sunsText; // Texto que muestra los soles
		Text waveText; // Texto que muestra la oleada
		Text plantText; // texto que muestra las plantas

	public:
		// CONSTRUCTOR
		GameInterface();

		void Update(int suns, int wave, int totalWaves, const string& plantName);
		void Render();
};

