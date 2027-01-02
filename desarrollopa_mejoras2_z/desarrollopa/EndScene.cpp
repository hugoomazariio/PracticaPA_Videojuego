#include "EndScene.h"
#include "MenuScene.h"
#include "Text.h"

EndScene::EndScene(bool wonArgument) : GameScene(), won(wonArgument) //Constructor
{
	Text* result = new Text(this->won ? "Has ganado" : "Has perdido");

	result->SetPosition(Vector3D(5, 4, 0)); //lo colocamos en el centro
	result->SetColor(Color(0, 0, 0, 1)); // lo pinta de negro
	this->AddGameObject(result); //lo dibujamos en la pantalla

	Text* help = new Text("Pulsa Enter para volver al menu"); //creamos el texto
	help->SetPosition(Vector3D(4, 3, 0)); //lo coloca debajo del primer texto
	help->SetColor(Color(0, 0, 0, 1)); //lo pinta de negro
	this->AddGameObject(help); //lo añade a la pantalla
}

void EndScene::ProcessKeyPressed(unsigned char key, int px, int py) {
	if (key == 13 && !this->IsFinished()) { //si presionamos enter
		this->SetNextScene(new MenuScene()); //volvemos al menu
	}
}