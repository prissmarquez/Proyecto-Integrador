#pragma once

#include <string>

using namespace std;

class Genero {
private:
    string nombre; //atrbuto: nombre del genero

public:
    Genero(); // constructor vacio
    Genero(string nombre); // constructor con parametro (nombre)

    string getNombre() const; // retorna el nombre del genero
    void setNombre(string nombre); //cambiar el nombre
};
