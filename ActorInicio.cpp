#include "UNIR-2D.h"
#include "ActorInicio.h"
#include "JuegoBuscaminas.h"

// boton jugar
static const float BTN_X = 170.0f;
static const float BTN_Y = 390.0f;
static const float BTN_W = 160.0f;
static const float BTN_H =  45.0f;

ActorInicio::ActorInicio(JuegoBuscaminas* juego) : m_juego(juego) {
}

bool ActorInicio::jugadorListoPara() const {
    return m_listo;
}

void ActorInicio::inicia() {
    ponPosicion(unir2d::Vector(0, 0));

    m_fondo = new unir2d::Rectangulo(500, 560);
    m_fondo->ponColor(unir2d::Color(40, 60, 40));
    m_fondo->ponPosicion(unir2d::Vector(0, 0));
    agregaDibujo(m_fondo);

    m_txtTitulo = new unir2d::Texto("DejaVuSans-Bold");
    m_txtTitulo->ponTamano(36);
    m_txtTitulo->ponColor(unir2d::Color(220, 220, 80));
    m_txtTitulo->ponPosicion(unir2d::Vector(120, 80));
    m_txtTitulo->ponCadena("BUSCAMINAS");
    agregaDibujo(m_txtTitulo);

    m_txtInstruc1 = new unir2d::Texto("DejaVuSans");
    m_txtInstruc1->ponTamano(16);
    m_txtInstruc1->ponColor(unir2d::Color(200, 200, 200));
    m_txtInstruc1->ponPosicion(unir2d::Vector(50, 200));
    m_txtInstruc1->ponCadena("Clic izquierdo: revelar celda");
    agregaDibujo(m_txtInstruc1);

    m_txtInstruc2 = new unir2d::Texto("DejaVuSans");
    m_txtInstruc2->ponTamano(16);
    m_txtInstruc2->ponColor(unir2d::Color(200, 200, 200));
    m_txtInstruc2->ponPosicion(unir2d::Vector(50, 240));
    m_txtInstruc2->ponCadena("Clic derecho: colocar bandera (P)");
    agregaDibujo(m_txtInstruc2);

    m_txtInstruc3 = new unir2d::Texto("DejaVuSans");
    m_txtInstruc3->ponTamano(16);
    m_txtInstruc3->ponColor(unir2d::Color(200, 200, 200));
    m_txtInstruc3->ponPosicion(unir2d::Vector(50, 300));
    m_txtInstruc3->ponCadena("Objetivo: descubrir todas las\nceldas sin mina.");
    agregaDibujo(m_txtInstruc3);

    m_boton = new unir2d::Rectangulo(BTN_W, BTN_H);
    m_boton->ponColor(unir2d::Color(80, 160, 80));
    m_boton->ponPosicion(unir2d::Vector(BTN_X, BTN_Y));
    agregaDibujo(m_boton);

    m_txtBoton = new unir2d::Texto("DejaVuSans-Bold");
    m_txtBoton->ponTamano(22);
    m_txtBoton->ponColor(unir2d::Color(255, 255, 255));
    m_txtBoton->ponPosicion(unir2d::Vector(BTN_X + 38, BTN_Y + 8));
    m_txtBoton->ponCadena("JUGAR");
    agregaDibujo(m_txtBoton);
}

void ActorInicio::termina() {
    if (m_fondo)       { extraeDibujo(m_fondo);       delete m_fondo;       m_fondo       = nullptr; }
    if (m_txtTitulo)   { extraeDibujo(m_txtTitulo);   delete m_txtTitulo;   m_txtTitulo   = nullptr; }
    if (m_txtInstruc1) { extraeDibujo(m_txtInstruc1); delete m_txtInstruc1; m_txtInstruc1 = nullptr; }
    if (m_txtInstruc2) { extraeDibujo(m_txtInstruc2); delete m_txtInstruc2; m_txtInstruc2 = nullptr; }
    if (m_txtInstruc3) { extraeDibujo(m_txtInstruc3); delete m_txtInstruc3; m_txtInstruc3 = nullptr; }
    if (m_boton)       { extraeDibujo(m_boton);       delete m_boton;       m_boton       = nullptr; }
    if (m_txtBoton)    { extraeDibujo(m_txtBoton);    delete m_txtBoton;    m_txtBoton    = nullptr; }
}

void ActorInicio::actualiza(double /*tiempo_seg*/) {
    if (unir2d::Raton::pulsando(unir2d::BotonRaton::izquierda)) {
        unir2d::Vector pos = unir2d::Raton::posicion();
        if (pos.x() >= BTN_X && pos.x() <= BTN_X + BTN_W &&
            pos.y() >= BTN_Y && pos.y() <= BTN_Y + BTN_H) {
            unir2d::Raton::consumePulsado(unir2d::BotonRaton::izquierda);
            m_listo = true;
        }
    }
}
