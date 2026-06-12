#include "Episodio.hpp"
#include <iostream>

Episodio::Episodio() : Video(), titulo(""), temporada(""), calif() {}

Episodio::Episodio(std::string id, std::string titulo, std::string duracion, Genero genero,
                   std::string temporada, int valorCalif)
    : Video(id, titulo, duracion, genero),  
      titulo(titulo),
      temporada(temporada),
      calif(valorCalif, id) {}

std::string Episodio::getTitulo() const {
    return titulo;
}

std::string Episodio::getTemporada() const {
    return temporada;
}

float Episodio::getCalif() const {
    return (float)calif.getValor();
}

void Episodio::setCalif(int valor) {
    calif.setValor(valor);
}

void Episodio::mostrarInfo() const {
    std::cout << "  > EPISODIO\n";
    std::cout << "    Titulo: " << titulo << "\n";
    std::cout << "    Temporada: " << temporada << "\n";
    std::cout << "    Duracion: " << duracion << "\n";
    std::cout << "    Genero: " << genero.getNombre() << "\n";
    if (calif.getValor() == 0)
        std::cout << "    Calificacion: Sin calificar\n";
    else
        std::cout << "    Calificacion: " << calif.getValor() << "/5\n";
}