#pragma once
#include "GameScene.h"

class EndScene : public GameScene //hereda de GameScene
{
private: 
	bool won; //true si se gana, false si se pierde

public: 
	//constructor
	EndScene(bool wonArgument); 
	void ProcessKeyPressed(unsigned char key, int px, int py) override; //lo llamamos al pulsar una tecla
};

