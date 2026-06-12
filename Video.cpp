#include "Video.hpp"
#include <iostream>

using namespace std;

Video::Video() : id(""), nombre(""), duracion(""), genero() {}

Video::Video(string id, string nombre, string duracion, Genero genero)
    : id(id), nombre(nombre), duracion(duracion), genero(genero) {}

Video::~Video() {}

string Video::getId() const {
    return id;
}

string Video::getNombre() const {
    return nombre;
}

string Video::getDuracion() const {
    return duracion;
}

Genero Video::getGenero() const {
    return genero;
}

void Video::setNombre(string nombre) {
    this->nombre = nombre;
}

void Video::mostrarInfo() const {
    cout << "ID: " << id << "\n";
    cout << "Nombre: " << nombre << "\n";
    cout << "Duracion: " << duracion << "\n";
    cout << "Genero: " << genero.getNombre() << "\n";
}

//Clase base que define la estructura común de Película y Episodio.
//Es abstracta (tiene métodos virtuales puros) 