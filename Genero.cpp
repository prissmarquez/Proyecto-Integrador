#include "Genero.hpp"

using namespace std;

// constructor vacio, se incializa el nombre con "Sin genero"
Genero::Genero() : nombre("Sin genero") {}

//constructor con parametro, recibe un nombre y lo asigna
Genero::Genero(string nombre) : nombre(nombre) {}

//retornar el nombre del genero
string Genero::getNombre() const {
    return nombre;
}

//cambir el nombre del genero
void Genero::setNombre(string nombre) {
    this->nombre = nombre;
}