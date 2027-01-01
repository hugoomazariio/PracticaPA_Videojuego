#include "MenuScene.h"
#include "LevelScene.h"

MenuScene::MenuScene() : GameScene() {
	this->addText("PLANTAS CONTRA ZOMBIES", 3.2, 7); // Título, arriba
	this->addText("Elimina a todos los zombies antes de que lleguen a tu casa", 0.0, 5); // Objetivo
	this->addText("W A S D: Mover el cursor", 3.8, 4); // Controles
	this->addText("1: Girasol	2: Lanzaguisantes	3: Nuez", 2.0, 3);
	this->addText("Espacio: Plantar", 5.0, 2);
	this->addText("Pulsa una tecla para empezar", 3.4, 0.5); // Abajo

}

void MenuScene::addText(const string& message, float x, float y) {
	Text* text = new Text(message); // Crea el texto
	text->SetPosition(Vector3D(x, y, 0)); // Lo colocamos
	text->SetColor(Color(0.0, 0.0, 0.0, 1.0)); // Color negro
	this->AddGameObject(text); // La escena lo dibuja y lo borra
}

void MenuScene::ProcessKeyPressed(unsigned char key, int px, int py) {
	// El cambio de pantalla no es instantáneo: si llega otra tecla antes, 
	// no creamos una segunda partida
	if (!this->IsFinished()) {					// Si aún no he pedido cambiar
		this->SetNextScene(new LevelScene());	// pide pasar a la partida
	}
}