#include "Episodio.hpp"
#include <iostream>

using namespace std;

Episodio::Episodio() : Video(), titulo(""), temporada(""), calif() {}

Episodio::Episodio(string id, string titulo, string duracion, Genero genero,
                   string temporada, int valorCalif)
    : Video(id, titulo, duracion, genero),
      titulo(titulo),
      temporada(temporada),
      calif(valorCalif, id) {}

string Episodio::getTitulo() const {
    return titulo;
}

string Episodio::getTemporada() const {
    return temporada;
}

float Episodio::getCalif() const {
    return (float)calif.getValor();
}

void Episodio::setCalif(int valor) {
    calif.setValor(valor);
}

void Episodio::mostrarInfo() const {
    cout << "  > EPISODIO\n";
    cout << "    Titulo: " << titulo << "\n";
    cout << "    Temporada: " << temporada << "\n";
    cout << "    Duracion: " << duracion << "\n";
    cout << "    Genero: " << genero.getNombre() << "\n";
    if (calif.getValor() == 0)
        cout << "    Calificacion: Sin calificar\n";
    else
        cout << "    Calificacion: " << calif.getValor() << "/5\n";
}