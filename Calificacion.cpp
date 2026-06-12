#include "Calificacion.hpp"

Calificacion::Calificacion() : valor(0), idVideo("") {}

//recibe un valor y un id de video, los asigna a los atributos
Calificacion::Calificacion(int valor, std::string idVideo)
    : valor(valor), idVideo(idVideo) {}

int Calificacion::getValor() const {
    return valor;
}

std::string Calificacion::getIdVideo() const {
    return idVideo;
}

void Calificacion::setValor(int valor) {
    this->valor = valor;
}

void Calificacion::setIdVideo(std::string idVideo) {
    this->idVideo = idVideo;
}

bool Calificacion::operator==(const Calificacion& otra) const {
    return valor == otra.valor;
}

bool Calificacion::operator<(const Calificacion& otra) const {
    return valor < otra.valor;
}