#include "Pelicula.hpp"
#include <iostream>

using namespace std;

Pelicula::Pelicula() : Video(), director(""), calif() {}

Pelicula::Pelicula(string id, string nombre, string duracion, Genero genero,
                   string director, int valorCalif)
    : Video(id, nombre, duracion, genero),
      director(director),
      calif(valorCalif, id) {}

string Pelicula::getDirector() const {
    return director;
}

float Pelicula::getCalif() const {
    return (float)calif.getValor();
}

void Pelicula::setCalif(int valor) {
    calif.setValor(valor);
}

void Pelicula::mostrarInfo() const {
    cout << "----- PELICULA -----\n";
    Video::mostrarInfo();
    cout << "Director: " << director << "\n";
    if (calif.getValor() == 0)
        cout << "Calificacion: Sin calificar\n";
    else
        cout << "Calificacion: " << calif.getValor() << "/5\n";
    cout << "--------------------\n";
}