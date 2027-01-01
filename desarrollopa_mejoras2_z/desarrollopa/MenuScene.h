#pragma once
#include "GameScene.h"
#include "Text.h"

// Pantalla de inicio: título e instrucciones. Hereda de GameScene
class MenuScene : public GameScene
{
	private:
		// Crea un texto en (x, y) y lo añade a la escena
		void addText(const string& text, float x, float y);
	public:
	// CONSTRUCTOR
		MenuScene(); // Prepara los textos

		// Empieza la partida al pusal cualquier tecla
		void ProcessKeyPressed(unsigned char key, int px, int py) override; // Redefine el motor
};

