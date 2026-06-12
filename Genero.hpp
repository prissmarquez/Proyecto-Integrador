#pragma once

#include <string>

class Genero {
private:
    std::string nombre;

public:
    Genero();
    Genero(std::string nombre);

    std::string getNombre() const;
    void setNombre(std::string nombre);
};
