#include "Video.hpp"
#include <iostream>

Video::Video() : id(""), nombre(""), duracion(""), genero() {}

Video::Video(std::string id, std::string nombre, std::string duracion, Genero genero)
    : id(id), nombre(nombre), duracion(duracion), genero(genero) {}

Video::~Video() {}

std::string Video::getId() const {
    return id;
}

std::string Video::getNombre() const {
    return nombre;
}

std::string Video::getDuracion() const {
    return duracion;
}

Genero Video::getGenero() const {
    return genero;
}

void Video::setNombre(std::string nombre) {
    this->nombre = nombre;
}

void Video::mostrarInfo() const {
    std::cout << "ID: " << id << "\n";
    std::cout << "Nombre: " << nombre << "\n";
    std::cout << "Duracion: " << duracion << "\n";
    std::cout << "Genero: " << genero.getNombre() << "\n";
}

//Clase base que define la estructura común de Película y Episodio.
//Es abstracta (tiene métodos virtuales puros) 