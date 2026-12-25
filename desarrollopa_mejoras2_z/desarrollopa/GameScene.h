#pragma once
#include "Scene.h"

// Clase que describe el comportamiento de todas las pantallas. Hereda de Scene
class GameScene :
    public Scene
{  
    private:
        GameScene* nextScene; // Puntero a pantalla que viene después

    protected:
        inline void SetNextScene(GameScene* sceneToSet) {
            this->nextScene = sceneToSet;
        }

     public:
     // CONSTRUCTOR
         GameScene() : Scene() {
             this->nextScene == nullptr; // Se inicializa a nulo, porque no se sabe cual va a ser la siguiente escena
         }
         
         inline GameScene* GetNextScene() { // Devuelve la escena siguiente
            return this->nextScene;
         }

        bool IsFinished() const { // Indica a game si tiene que cambiar de escena
            return this->nextScene != nullptr; // Si la siguiente escena es distinta de null, hay que cambiarla
            
        }
};

