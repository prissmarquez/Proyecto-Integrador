#pragma once

#include <string>
#include "Genero.hpp" //la clase video necesita el genero 

class Video {
protected: //las clases hijas pueden acceder, pero no el público
    std::string id;
    std::string nombre;
    std::string duracion;
    Genero genero;

public:
    Video();
    Video(std::string id, std::string nombre, std::string duracion, Genero genero);
    virtual ~Video();  // destructor virtual: necesario al borrar via Video* 
    //MPORTANTE para clases base polimórficas

    std::string getId() const;
    std::string getNombre() const;
    std::string getDuracion() const;
    Genero getGenero() const;

    void setNombre(std::string nombre);

    // Metodo virtual: las hijas lo sobreescriben (override).
    virtual void mostrarInfo() const;

    // Metodos virtuales puros: obligan a cada hija a implementarlos.
    virtual float getCalif() const = 0;
    virtual void setCalif(int valor) = 0;
};
