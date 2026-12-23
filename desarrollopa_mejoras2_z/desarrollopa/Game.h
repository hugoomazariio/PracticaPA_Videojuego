#pragma once
#include "Teapot.h"
#include "Cube.h"
#include "Sphere.h"
#include "Display.h"
#include "Torus.h"
#include "Cylinder.h"
#include "Scene.h"
#include "Triangle.h"
#include "ModelLoader.h"
#include "MaterialModelLoader.h"
#include "Text.h"
#include "GameScene.h"
#include <chrono>

using namespace std;
using namespace std::chrono;

class Game
{
private:
	const float TIME_INCREMENT = 1; //ms en tiempo de juego
	const long UPDATE_PERIOD = 16; //periodo en ms de actualización

	milliseconds initialMilliseconds;
	long lastUpdatedTime;

	GameScene* activeScene;

	void changeSceneIfFinished(); // Cambia a la siguiente escena asociada

public:

	Game() : activeScene(nullptr),
		initialMilliseconds(duration_cast<milliseconds>(system_clock::now().time_since_epoch())),
		lastUpdatedTime(0) {}

	~Game() {
		delete this->activeScene;
	}

	void Init();
	void Render();
	void Update();
	void ProcessKeyPressed(unsigned char key, int px, int py);
	void ProcessMouseMovement(int x, int y);
	void ProcessMouseClicked(int button, int state, int x, int y);
};

