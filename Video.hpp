#pragma once

#include <string>
#include "Genero.hpp" //la clase video necesita el genero

using namespace std;

class Video {
protected: //las clases hijas pueden acceder, pero no el público
    string id;
    string nombre;
    string duracion;
    Genero genero;

public:
    Video();
    Video(string id, string nombre, string duracion, Genero genero);
    virtual ~Video();  // destructor virtual: necesario al borrar via Video*
    //MPORTANTE para clases base polimórficas

    string getId() const;
    string getNombre() const;
    string getDuracion() const;
    Genero getGenero() const;

    void setNombre(string nombre);

    // Metodo virtual: las hijas lo sobreescriben (override).
    virtual void mostrarInfo() const;

    // Metodos virtuales puros: obligan a cada hija a implementarlos.
    virtual float getCalif() const = 0;
    virtual void setCalif(int valor) = 0;
};
