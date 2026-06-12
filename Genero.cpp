#include "Genero.hpp"

// constructor vacio, se incializa el nombre con "Sin genero"
Genero::Genero() : nombre("Sin genero") {}

//constructor con parametro, recibe un nombre y lo asigna
Genero::Genero(std::string nombre) : nombre(nombre) {}

//retornar el nombre del genero
std::string Genero::getNombre() const {
    return nombre;
}

//cambir el nombre del genero
void Genero::setNombre(std::string nombre) {
    this->nombre = nombre;
}