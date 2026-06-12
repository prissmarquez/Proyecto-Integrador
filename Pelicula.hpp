#pragma once

#include "Video.hpp" //hereda del video
#include "Calificacion.hpp" //usa calificacion para almacenar la calificacion de la pelicula
#include <string>

//herencia public: Pelicula hereda publicamente de Video, 
//por lo que los atributos y metodos publicos de Video son publicos en Pelicula
class Pelicula : public Video {
private:
    std::string director;
    Calificacion calif;

public:
    Pelicula();
    Pelicula(std::string id, std::string nombre, std::string duracion, Genero genero,
             std::string director, int valorCalif);

    std::string getDirector() const;

      // Sobrescrituras de los métodos virtuales puros de Video
    void mostrarInfo() const override;
    float getCalif() const override;
    void setCalif(int valor) override;
};
