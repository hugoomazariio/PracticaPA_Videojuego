#include "GameInterface.h"

GameInterface::GameInterface() { // Indica color y posición del texto
	this->sunsText.SetColor(Color(0.0, 0.0, 0.0, 1.0));
	this->sunsText.SetPosition(Vector3D(0.0, 8.0, 1.0));

	this->plantText.SetColor(Color(0.0, 0.0, 0.0, 1.0));
	this->plantText.SetPosition(Vector3D(4.0, 8.0, 1.0));

	this->waveText.SetColor(Color(0.0, 0.0, 0.0, 1.0));
	this->waveText.SetPosition(Vector3D(10.0, 8.0, 1.0));
}

void GameInterface::Update(int suns, int wave, int totalWaves, const string& plantName) { // Actualiza el texto que se muestra
	this->sunsText.SetText("Soles: " + to_string(suns));
	this->plantText.SetText("Planta: " + plantName);
	this->waveText.SetText("Oleada: " + to_string(wave) + "/" + to_string(totalWaves));
}

void GameInterface::Render() {
	this->sunsText.Render();
	this->plantText.Render();
	this->waveText.Render();
}