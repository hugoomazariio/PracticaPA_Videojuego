#include "GameEntity.h"
#include <cmath>

using namespace std;

// Solid deja que la clase base guarde la posición.
// Los atributos propios se inicializan en la misma lista

// CONSTRUCTOR
GameEntity::GameEntity(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument)
	: Solid(positionArgument), model(modelArgument), size(sizeArgument), active(true)
{}

bool GameEntity::CollidesWith(GameEntity& other) {

	// Una entidad ya eliminada no choca con nada. Así un guisante que ya ha
	// dado a un zombi no vuelve a dar a otro en la misma actualización
	if (!this->IsActive() || !other.IsActive()) {
		return false;
	}

	// Copiamos los vectores a variables locales para poder usar GetX(), GetY(), GetZ()
	Vector3D myPosition = this->GetPosition(); // Mi posición
	Vector3D otherPosition = other.GetPosition(); // La otra posición
	Vector3D mySize = this->getSize(); // Mi tamaño
	Vector3D otherSize = other.getSize(); // El otro tamaño

	// Dos cajas se solapan en un eje si la distancia entre sus centros es menor
	// que la suma de sus medias medidas
	bool overlapX = fabs(myPosition.GetX() - otherPosition.GetX()) < (mySize.GetX() + otherSize.GetX()) / 2; // fabs da la distancia sin signo
	bool overlapY = fabs(myPosition.GetY() - otherPosition.GetY()) < (mySize.GetY() + otherSize.GetY()) / 2; // En vertical
	bool overlapZ = fabs(myPosition.GetZ() - otherPosition.GetZ()) < (mySize.GetZ() + otherSize.GetZ()) / 2; // En profundidad

	// Solo hay un choque si se solapan los tres ejes a la vez
	return overlapX && overlapY && overlapZ;
}

void GameEntity::Render() {
	if(this->model == nullptr) // Sin dibujo no hay nada que pintar
	{
		return;
	}

	// Como el modelo es compartido, justo antes de dibujarlo lo colocamos
	// donde está esta entidad
	this->model->SetPosition(this->GetPosition()); // Mueve el dibujo a mi posición
	this->model->SetOrientation(this->GetOrientation()); // Le pone mi giro
	this->model->Render(); // Lo pinta

	// MaterialTriangle cambia el estado de OpenGL y no lo deja como estaba.
	// Lo restauramos para que el césped y demás objetos de color se vean bien.
	float black[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Define el color negro
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, black); // quita el brillo que dejó el modelo
	glEnable(GL_COLOR_MATERIAL); // vuelve a mandar glColor, vuelve a activar los colores normales

}