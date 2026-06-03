#include "UNIR-2D.h"
#include "ActorTablero.h"

ActorTablero::ActorTablero(Tablero* tablero) : m_tablero(tablero) {
}

void ActorTablero::inicia() {
    ponPosicion(unir2d::Vector(TABLERO_X, TABLERO_Y));

    int total = m_tablero->filas() * m_tablero->columnas();

    for (int i = 0; i < total; i++) {
        int fila = i / m_tablero->columnas();
        int col  = i % m_tablero->columnas();

        auto* rect = new unir2d::Rectangulo(TAMANO_CELDA - 2.0f, TAMANO_CELDA - 2.0f);
        rect->ponPosicion(unir2d::Vector(col * TAMANO_CELDA, fila * TAMANO_CELDA));
        agregaDibujo(rect);
        m_rectCeldas.push_back(rect);

        auto* txt = new unir2d::Texto("DejaVuSansMono-Bold");
        txt->ponTamano(18);
        txt->ponPosicion(unir2d::Vector(col * TAMANO_CELDA + 12.0f, fila * TAMANO_CELDA + 8.0f));
        txt->ponCadena("");
        agregaDibujo(txt);
        m_txtCeldas.push_back(txt);
    }
}

void ActorTablero::termina() {
    for (auto* r : m_rectCeldas) { extraeDibujo(r); delete r; }
    for (auto* t : m_txtCeldas)  { extraeDibujo(t); delete t; }
    m_rectCeldas.clear();
    m_txtCeldas.clear();
}

void ActorTablero::actualiza(double /*tiempo_seg*/) {
    // mina revelada = partida perdida, hay que mostrar el resto
    bool juegoAcabado = false;
    for (int f = 0; f < m_tablero->filas(); f++) {
        for (int c = 0; c < m_tablero->columnas(); c++) {
            const Celda& cel = m_tablero->celda(f, c);
            if (cel.tieneMina && cel.revelada) {
                juegoAcabado = true;
            }
        }
    }

    for (int f = 0; f < m_tablero->filas(); f++) {
        for (int c = 0; c < m_tablero->columnas(); c++) {
            actualizarCelda(f, c, juegoAcabado);
        }
    }
}

void ActorTablero::actualizarCelda(int fila, int col, bool mostrarMinas) {
    int idx = fila * m_tablero->columnas() + col;
    const Celda& cel = m_tablero->celda(fila, col);

    unir2d::Rectangulo* rect = m_rectCeldas[idx];
    unir2d::Texto*      txt  = m_txtCeldas[idx];

    if (cel.revelada) {
        if (cel.tieneMina) {
            rect->ponColor(unir2d::Color(220, 50, 50));
            txt->ponCadena("*");
            txt->ponColor(unir2d::Color(255, 255, 255));
        } else if (cel.minasCercanas > 0) {
            rect->ponColor(unir2d::Color(210, 210, 190));
            txt->ponCadena(std::to_string(cel.minasCercanas));
            txt->ponColor(colorNumero(cel.minasCercanas));
        } else {
            rect->ponColor(unir2d::Color(210, 210, 190));
            txt->ponCadena("");
        }
    } else if (cel.tieneBandera) {
        rect->ponColor(unir2d::Color(180, 100, 20));
        txt->ponCadena("P");
        txt->ponColor(unir2d::Color(255, 255, 255));
    } else if (mostrarMinas && cel.tieneMina) {
        rect->ponColor(unir2d::Color(150, 150, 150));
        txt->ponCadena("*");
        txt->ponColor(unir2d::Color(30, 30, 30));
    } else {
        rect->ponColor(unir2d::Color(100, 140, 100));
        txt->ponCadena("");
    }
}

unir2d::Color ActorTablero::colorNumero(int numero) const {
    switch (numero) {
        case 1: return unir2d::Color(0,   0,   200);
        case 2: return unir2d::Color(0,   130,  0);
        case 3: return unir2d::Color(200,  0,   0);
        case 4: return unir2d::Color(0,    0,  130);
        case 5: return unir2d::Color(130,  0,   0);
        case 6: return unir2d::Color(0,   130, 130);
        case 7: return unir2d::Color(130,  0,  130);
        default: return unir2d::Color(80,  80,  80);
    }
}
