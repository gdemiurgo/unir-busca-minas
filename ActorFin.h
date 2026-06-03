#pragma once

#include "UNIR-2D.h"
#include "Tablero.h"

class ActorFin : public unir2d::ActorBase {
public:
    ActorFin(EstadoPartida resultado);

    bool reiniciar() const;

protected:
    void inicia()                     override;
    void termina()                    override;
    void actualiza(double tiempo_seg) override;

private:
    EstadoPartida       m_resultado;
    bool                m_reiniciar = false;

    unir2d::Rectangulo* m_fondo      = nullptr;
    unir2d::Texto*      m_txtResultado = nullptr;
    unir2d::Texto*      m_txtMensaje   = nullptr;
    unir2d::Rectangulo* m_boton        = nullptr;
    unir2d::Texto*      m_txtBoton     = nullptr;
};
