#pragma once

#include "UNIR-2D.h"
#include "Tablero.h"

class JuegoBuscaminas;

class ActorEntrada : public unir2d::ActorBase {
public:
    ActorEntrada(JuegoBuscaminas* juego);

protected:
    void inicia()                     override;
    void actualiza(double tiempo_seg) override;

private:
    JuegoBuscaminas* m_juego;

    void procesarClic(int fila, int col);
    void procesarBandera(int fila, int col);

    void revelarRecursivo(Tablero* tablero, int fila, int col);
    bool comprobarVictoria(Tablero* tablero) const;

    bool coordenadasValidas(Tablero* tablero, int fila, int col) const;
};
