#pragma once

#include "UNIR-2D.h"

class JuegoBuscaminas;

class ActorInicio : public unir2d::ActorBase {
public:
    ActorInicio(JuegoBuscaminas* juego);

    bool jugadorListoPara() const;

protected:
    void inicia()                     override;
    void termina()                    override;
    void actualiza(double tiempo_seg) override;

private:
    JuegoBuscaminas*    m_juego;
    bool                m_listo = false;

    unir2d::Rectangulo* m_fondo       = nullptr;
    unir2d::Texto*      m_txtTitulo   = nullptr;
    unir2d::Texto*      m_txtInstruc1 = nullptr;
    unir2d::Texto*      m_txtInstruc2 = nullptr;
    unir2d::Texto*      m_txtInstruc3 = nullptr;
    unir2d::Rectangulo* m_boton       = nullptr;
    unir2d::Texto*      m_txtBoton    = nullptr;
};
