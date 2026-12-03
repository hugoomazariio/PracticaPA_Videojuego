#include "Game.h"
#include "ModelLoader.h"
#include <iostream>
#include <fstream>


void Game::Init()
{
	cout << "[GAME] Init..." << endl;
}

void Game::Render()
{
	this->mainScene.Render();
}

void Game::Update()
{
	//cout << "[GAME] Update..." << endl;
	this->mainScene.Update();
}

void Game::ProcessKeyPressed(unsigned char key, int px, int py)
{
	if (key == 'k' || key == 'K')
	{
		float randomRed = (rand() % 100)/100.0;
		float randomGreen = (rand() % 100) / 100.0;
		float randomBlue = (rand() % 100) / 100.0;

		Sphere* sphere1 = new Sphere();
		sphere1->SetPosition(Vector3D(0.0, 4.0, 0.0));
		sphere1->SetColor(Color(randomRed, randomGreen, randomBlue, 0.8f));
		sphere1->SetSpeed(Vector3D(0.02, 0.03, 0.02));
		this->mainScene.AddGameObject(sphere1);
	}
	else if (key == 't' || key == 'T') {
		Triangle* triangle1 = new Triangle();
		triangle1->SetVertex0(Vector3D(1.0, 1.0, 1.0));
		triangle1->SetVertex1(Vector3D(3.0, 1.0, 1.0));
		triangle1->SetVertex2(Vector3D(2.0, 3.0, 1.0));

		this->mainScene.AddGameObject(triangle1); // Meto el triangulo a la escena 
		// Al ejecutar el programa y pulsar la tecla T, se verá un triangulo en la escena.
	}
	else if (key == 'm' || key == 'M') {
		ModelLoader* loader = new ModelLoader(); // Instanciamos un objeto de la clase ModelLoader
		
		loader->LoadModel("..\\3dModels\\heart.obj"); // Carga el modelo del archivo obj
		Model* p_model = new Model(); // Al ser tiempo de ejecución, memoria dinámica, creamos un puntero a un objeto de la clase Model

		// Lo apuntado por p_model, ahora quiero que sea esto.
		// Estoy cogiendo el modelo cargado en el ModelLoader y lo estoy asignando al puntero p_model.
		*p_model = loader->GetModel(); // Obtenemos el modelo cargado en el ModelLoader
		p_model->SetPosition(Vector3D(0.0, 4.0, 0.0)); // Posicionamos el modelo en la escena
		p_model->SetOrientationSpeed(Vector3D(0.0, 0.2, 0.0)); // Le damos velocidad de rotación al modelo (No rota sobre su centro, rota sobre uno de sus extremos)
		p_model->SetColor(Color(0.9, 0.1, 0.1, 1));
		this->mainScene.AddGameObject(p_model); // Añadimos el modelo a la escena
	
		loader->Clear();

		loader->LoadModel("..\\3dModels\\diamond.obj"); // Carga el modelo del archivo obj
		Model* p_model2 = new Model(); // Al ser tiempo de ejecución, memoria dinámica, creamos un puntero a un objeto de la clase Model

		// Lo apuntado por p_model, ahora quiero que sea esto.
		// Estoy cogiendo el modelo cargado en el ModelLoader y lo estoy asignando al puntero p_model.
		*p_model2 = loader->GetModel(); // Obtenemos el modelo cargado en el ModelLoader
		p_model2->SetPosition(Vector3D(3.0, 4.0, 0.0)); // Posicionamos el modelo en la escena
		p_model2->SetOrientationSpeed(Vector3D(0.001, 0.001, 0.0)); // Le damos velocidad de rotación al modelo (No rota sobre su centro, rota sobre uno de sus extremos)
		p_model2->SetSpeed({ 0.001, 0.002, 0.002 });
		p_model2->SetColor(Color(0.9, 0.1, 0.9, 1));
		this->mainScene.AddGameObject(p_model2); // Añadimos el modelo a la escena

		loader->Clear();
	}
}

void Game::ProcessMouseClicked(int button, int state, int x, int y)
{
	cout << "[GAME] Click:" << button << endl;
}

void Game::ProcessMouseMovement(int x, int y)
{
	cout << "[GAME] Movement:" << x << ", " << y << endl;
}
