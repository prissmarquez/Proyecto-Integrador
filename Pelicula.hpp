#pragma once

#include "Video.hpp"
#include "Calificacion.hpp"
#include <string>

class Pelicula : public Video {
private:
    std::string director;
    Calificacion calif;

public:
    Pelicula();
    Pelicula(std::string id, std::string nombre, std::string duracion, Genero genero,
             std::string director, int valorCalif);

    std::string getDirector() const;

    void mostrarInfo() const override;
    float getCalif() const override;
    void setCalif(int valor) override;
};
