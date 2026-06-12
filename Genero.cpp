#include "Genero.hpp"

Genero::Genero() : nombre("Sin genero") {}

Genero::Genero(std::string nombre) : nombre(nombre) {}

std::string Genero::getNombre() const {
    return nombre;
}

void Genero::setNombre(std::string nombre) {
    this->nombre = nombre;
}