#include "Pelicula.hpp"
#include <iostream>

Pelicula::Pelicula() : Video(), director(""), calif() {}

Pelicula::Pelicula(std::string id, std::string nombre, std::string duracion, Genero genero,
                   std::string director, int valorCalif)
    : Video(id, nombre, duracion, genero),      
      director(director),
      calif(valorCalif, id) {}

std::string Pelicula::getDirector() const {
    return director;
}

float Pelicula::getCalif() const {
    return (float)calif.getValor();
}

void Pelicula::setCalif(int valor) {
    calif.setValor(valor);
}

void Pelicula::mostrarInfo() const {
    std::cout << "----- PELICULA -----\n";
    Video::mostrarInfo();                 
    std::cout << "Director: " << director << "\n";
    if (calif.getValor() == 0)
        std::cout << "Calificacion: Sin calificar\n";
    else
        std::cout << "Calificacion: " << calif.getValor() << "/5\n";
    std::cout << "--------------------\n";
}