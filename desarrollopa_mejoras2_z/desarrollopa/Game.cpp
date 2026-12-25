#include "Game.h"
#include "Board.h"
#include <iostream>
#include <fstream>

// DEPURACIÓN -- PARA PROBAR EL CAMBIO DE ESCENAS: CUANDO TENGAMOS MENÚ SE ELIMINAN
class PantallaB : public GameScene
{
public:
	PantallaB()
	{
		Text* text = new Text("Pantalla B");
		text->SetPosition(Vector3D(5, 4, 0));
		text->SetColor(Color(0, 0, 0, 1));
		this->AddGameObject(text);
	}
};

class PantallaA : public GameScene
{
public:
	PantallaA()
	{
		// DIBUJAMOS EL TABLERO
		Board board(5, 9, this->GetBoundary().GetX(), this->GetBoundary().GetY());

		for (int row = 0; row < board.GetRows(); row++) { // Recorremos las filas
			for (int column = 0; column < board.GetColumns(); column++) { // Recorremos las columnas
				Cuboid* cell = new Cuboid(); // Creamos una celda
				cell->SetLength(1.4); // 7(alto de tablero) / 5(filas)
				cell->SetHeight(1.2); // 14(ancho de tablero) / 9(columnas)
				cell->SetWidth(0.1);
				cell->SetPosition(board.GetCellPosition(row, column));
				cell->SetColor(Color(0.2, 0.7, 0.2, 1));

				if (row == 0 && column == 0) { // Si 
					cell->SetColor(Color(0.9, 0.1, 0.1, 1));
				}

				this->AddGameObject(cell);
			}
		}
	}

	void ProcessKeyPressed(unsigned char key, int px, int py) override
	{
		if (key == 'e' || key == 'E')
		{
			this->SetNextScene(new PantallaB());
		}
	}
};
// ------ DEPURACIÓN -- ELIMINAR HASTA AQUI

void Game::Init()
{
	cout << "[GAME] Init..." << endl;
	/*
	GameScene* mainScene = new GameScene();
	mainScene->SetDrawBoundary(true);
	*/
	this->activeScene = new PantallaA();
}

void Game::Render()
{
	this->activeScene->Render();
}

void Game::changeSceneIfFinished() {
	if (this->activeScene->IsFinished()) {
		GameScene* next = this->activeScene->GetNextScene(); // Guardamos la escena que hay que cambiar
		delete this->activeScene; // Eliminamos la escena actual
		this->activeScene = next; // Cambiamos a la siguiente escena, que ahora es la actual
	}
}

void Game::Update()
{
	milliseconds currentTime = duration_cast<milliseconds>(system_clock::now().time_since_epoch());

	if ((currentTime.count() - this->initialMilliseconds.count()) - this->lastUpdatedTime > UPDATE_PERIOD)
	{
		this->activeScene->Update(TIME_INCREMENT);
		this->lastUpdatedTime = currentTime.count() - this->initialMilliseconds.count();
		this->changeSceneIfFinished(); // Comprobamos si debemos cambiar la escena tras actualizarla
		//cout << ">>>>>>> update ..." << endl;
	}
	else
	{
		//cout << "no update ..." << endl;
	}
}

void Game::ProcessKeyPressed(unsigned char key, int px, int py)
{
	/* DEPURACIÓN -- LO DEJO AQUI PARA QUIEN CARGUE MODELOS TENGA EJEMPLOS
	if (key == '1' || key == '2' || key == '3' || key == '4')
	{
		int index = (key - '0') - 1;
		if (index < this->scenes.size())
		{
			this->activeScene = this->scenes[index];
		}
	}
	else if (key == 'k' || key == 'K')
	{
		float randomRed = (rand() % 100)/100.0;
		float randomGreen = (rand() % 100) / 100.0;
		float randomBlue = (rand() % 100) / 100.0;

		Sphere* sphere1 = new Sphere();
		sphere1->SetPosition(Vector3D(0.0, 4.0, 0.0));
		sphere1->SetColor(Color(randomRed, randomGreen, randomBlue, 0.8f));
		sphere1->SetSpeed(Vector3D(0.02, 0.03, 0.02));
		sphere1->SetIsAffectedByGravity(true);
		this->activeScene->AddGameObject(sphere1);
	}
	else if (key == 'm' || key == 'M')
	{
		cout << "Has pulsado m o M..." << endl;
		ModelLoader* loader = new ModelLoader();
		
		loader->LoadModel("..\\3dModels\\heart.obj");
		Model* model = new Model();
		*model = loader->GetModel();
		model->SetPosition(Vector3D(0.0, 4.0, 1.0));
		model->SetOrientationSpeed(Vector3D(0.0, 1.2, 0));
		model->Paint(Color(0.9, 0.1, 0.1, 1));
		this->activeScene->AddGameObject(model);

		loader->Clear();
		
		loader->LoadModel("..\\3dModels\\diamond.obj");
		Model* model2 = new Model();
		*model2 = loader->GetModel();
		model2->SetPosition(Vector3D(3.0, 4.0, 1.0));
		model2->SetOrientationSpeed(Vector3D(0.0, 1.2, 0));
		model2->Paint(Color(0.1, 0.2, 0.7, 1));
		this->activeScene->AddGameObject(model2);

		loader->Clear();

		loader->LoadModel("..\\3dModels\\SimpleCoin.obj");
		Model* model3 = new Model();
		*model3 = loader->GetModel();
		model3->SetPosition(Vector3D(3.0, 6.0, 1.0));
		model3->SetOrientationSpeed(Vector3D(0.0, 1.2, 0));
		model3->Paint(Color(0.9, 0.9, 0.1, 1));
		this->activeScene->AddGameObject(model3);

		MaterialModelLoader* materialLoader = new MaterialModelLoader("..\\3dModels\\");
		MaterialModel* taxi = new MaterialModel();
		materialLoader->LoadModel("..\\3dModels\\Taxi.obj");
		*taxi = materialLoader->GetMaterialModel();
		taxi->SetPosition(Vector3D(0, 5, 1));
		taxi->SetOrientationSpeed(Vector3D(0.3, 0.9, 0.1));
		this->activeScene->AddGameObject(taxi);

		materialLoader->Clear();

	}
	else if (key == 'p' || key == 'P')
	{
		Vector3D vector1(7.2f, 3.0f, 4.5f);
		Vector3Di vectorEntero(1, 2, 3);

		Vector3Di enteroProducto = vectorEntero * 3;
		cout << "Con enteros: " << enteroProducto.GetX() << ", " << enteroProducto.GetY() << ", " << enteroProducto.GetZ() << endl;

		Vector3D floatProducto = vector1 * 3.7;
		cout << "Con float: " << floatProducto.GetX() << ", " << floatProducto.GetY() << ", " << floatProducto.GetZ() << endl;
	}
	else if (key == 't' || key == 'T')
	{
		Text* text = new Text("Mensaje de texto");
		text->SetPosition(Vector3D(3.0, 3.0, 1.0));
		text->SetColor(Color(0, 0, 0, 1));
		text->SetSpeed(Vector3D(0.04, 0, 0.0));
		this->activeScene->AddGameObject(text);


	}
	*/

	this->activeScene->ProcessKeyPressed(key, px, py);

}

void Game::ProcessMouseClicked(int button, int state, int x, int y)
{
	cout << "[GAME] Click:" << button << endl;
}

void Game::ProcessMouseMovement(int x, int y)
{
	cout << "[GAME] Movement:" << x << ", " << y << endl;
	this->activeScene->ProcessMouseMovement(x, y);
}

