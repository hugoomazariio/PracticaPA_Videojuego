#pragma once
#include "Solid.h"

// Clase que describe cualquier elemento que aparece en el tablero. Hereda de Solid
class GameEntity : public Solid
{
    private:
        Solid* model; // Su dibujo
        Vector3D size; // Ancho, alto y fondo, para hacer las colisiones
        bool active; // Indica que está activa o hay que quitarla de la partida

    public:
        // CONSTRUCTOR
        GameEntity(Solid* modelArgument, Vector3D positionArgument, Vector3D sizeArgument);

        // MÉTODOS DE ACCESO
        inline bool IsActive() { return this->active; }
        inline void Deactivaet() { this->active = false; }

        bool CollidesWith(const GameEntity& other); // Detecta si se solapan dos cajas

        void Render() override; 
};

