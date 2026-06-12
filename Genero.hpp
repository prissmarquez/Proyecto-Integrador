#pragma once

#include <string>

class Genero {
private:
    std::string nombre; //atrbuto: nombre del genero

public:
    Genero(); // constructor vacio 
    Genero(std::string nombre); // constructor con parametro (nombre)

    std::string getNombre() const; // retorna el nombre del genero
    void setNombre(std::string nombre); //cambiar el nombre
};
