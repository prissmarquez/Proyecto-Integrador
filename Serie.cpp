#include "Serie.hpp"
#include "Calificacion.hpp"
#include <iostream>

Serie::Serie() : id(""), nombre(""), temporadas(0) {}

Serie::Serie(std::string id, std::string nombre, int temporadas)
    : id(id), nombre(nombre), temporadas(temporadas) {}

Serie::~Serie() {
    for (unsigned int i = 0; i < episodios.size(); i++) {
        delete episodios[i];
    }
    episodios.clear();
}

std::string Serie::getId() const {
    return id;
}

std::string Serie::getNombre() const {
    return nombre;
}

int Serie::getTemporadas() const {
    return temporadas;
}

const std::vector<Episodio*>& Serie::getEpisodios() const {
    return episodios;
}

void Serie::agregarEpisodio(Episodio* e) {
    episodios.push_back(e);
}

void Serie::mostrarInfo() const {
    std::cout << "===== SERIE =====\n";
    std::cout << "Nombre: " << nombre << "\n";
    std::cout << "Temporadas: " << temporadas << "\n";
    std::cout << "Episodios registrados: " << episodios.size() << "\n";
    std::cout << "=================\n";
}

void Serie::mostrarEpisodios() const {
    mostrarInfo();
    if (episodios.empty()) {
        std::cout << "(Esta serie no tiene episodios registrados)\n";
        return;
    }
    for (unsigned int i = 0; i < episodios.size(); i++) {
        episodios[i]->mostrarInfo();
    }
}

void Serie::mostrarInfo(bool conEpisodios) const {
    mostrarInfo();
    if (conEpisodios) {
        if (episodios.empty()) {
            std::cout << "(Esta serie no tiene episodios registrados)\n";
        } else {
            for (unsigned int i = 0; i < episodios.size(); i++) {
                episodios[i]->mostrarInfo();
            }
        }
    }
}

void Serie::mostrarEpisodiosPorCalif(int valor) const {
    std::cout << "\nEpisodios de \"" << nombre
              << "\" con calificacion " << valor << ":\n\n";
    Calificacion buscar(valor, "");
    bool encontrado = false;
    for (unsigned int i = 0; i < episodios.size(); i++) {
        Calificacion c((int)episodios[i]->getCalif(), episodios[i]->getId());
        if (c == buscar) {
            episodios[i]->mostrarInfo();
            encontrado = true;
        }
    }
    if (!encontrado) {
        std::cout << "No hay episodios con esa calificacion en esta serie.\n";
    }
}