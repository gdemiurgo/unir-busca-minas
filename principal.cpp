#include "UNIR-2D.h"
#include "JuegoBuscaminas.h"

int main() {
    JuegoBuscaminas* juego = new JuegoBuscaminas{};
    unir2d::Motor*   motor = new unir2d::Motor{};

    motor->ejecuta(juego);

    delete motor;
    delete juego;

    return 0;
}
