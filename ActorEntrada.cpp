#include "UNIR-2D.h"
#include "ActorEntrada.h"
#include "JuegoBuscaminas.h"
#include "ActorTablero.h"

ActorEntrada::ActorEntrada(JuegoBuscaminas* juego) : m_juego(juego) {
}

void ActorEntrada::inicia() {
}

void ActorEntrada::actualiza(double /*tiempo_seg*/) {
    if (m_juego->estadoPartida() != EstadoPartida::jugando) return;

    unir2d::Vector posMouse = unir2d::Raton::posicion();

    // pixel -> celda
    int col  = (int)((posMouse.x() - TABLERO_X) / TAMANO_CELDA);
    int fila = (int)((posMouse.y() - TABLERO_Y) / TAMANO_CELDA);

    if (!coordenadasValidas(m_juego->tablero(), fila, col)) return;

    if (unir2d::Raton::pulsando(unir2d::BotonRaton::izquierda)) {
        unir2d::Raton::consumePulsado(unir2d::BotonRaton::izquierda);
        procesarClic(fila, col);
    }

    if (unir2d::Raton::pulsando(unir2d::BotonRaton::derecha)) {
        unir2d::Raton::consumePulsado(unir2d::BotonRaton::derecha);
        procesarBandera(fila, col);
    }
}

void ActorEntrada::procesarClic(int fila, int col) {
    Tablero* tablero = m_juego->tablero();
    const Celda& cel = tablero->celda(fila, col);

    if (cel.revelada || cel.tieneBandera) return;

    if (cel.tieneMina) {
        tablero->revelar(fila, col);
        m_juego->setEstadoPartida(EstadoPartida::perdido);
        return;
    }

    revelarRecursivo(tablero, fila, col);

    if (comprobarVictoria(tablero)) {
        m_juego->setEstadoPartida(EstadoPartida::ganado);
    }
}

void ActorEntrada::procesarBandera(int fila, int col) {
    Tablero* tablero = m_juego->tablero();
    if (!tablero->celda(fila, col).revelada) {
        tablero->alternarBandera(fila, col);
    }
}

void ActorEntrada::revelarRecursivo(Tablero* tablero, int fila, int col) {
    if (!coordenadasValidas(tablero, fila, col)) return;

    const Celda& cel = tablero->celda(fila, col);
    if (cel.revelada || cel.tieneBandera || cel.tieneMina) return;

    tablero->revelar(fila, col);

    if (cel.minasCercanas == 0) {
        int desplazamientos[8][2] = {
            {-1,-1}, {-1,0}, {-1,1},
            { 0,-1},          { 0,1},
            { 1,-1}, { 1,0}, { 1,1}
        };
        for (auto& d : desplazamientos) {
            revelarRecursivo(tablero, fila + d[0], col + d[1]);
        }
    }
}

bool ActorEntrada::comprobarVictoria(Tablero* tablero) const {
    int celdasSinMina = tablero->filas() * tablero->columnas() - tablero->totalMinas();
    return tablero->celdasReveladas() >= celdasSinMina;
}

bool ActorEntrada::coordenadasValidas(Tablero* tablero, int fila, int col) const {
    return fila >= 0 && fila < tablero->filas() && col >= 0 && col < tablero->columnas();
}
