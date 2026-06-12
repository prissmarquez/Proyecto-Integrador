#pragma once

#include "Video.hpp" //hereda del video
#include "Calificacion.hpp" //usa calificacion para almacenar la calificacion de la pelicula
#include <string>

using namespace std;

//herencia public: Pelicula hereda publicamente de Video,
//por lo que los atributos y metodos publicos de Video son publicos en Pelicula
class Pelicula : public Video {
private:
    string director;
    Calificacion calif;

public:
    Pelicula();
    Pelicula(string id, string nombre, string duracion, Genero genero,
             string director, int valorCalif);

    string getDirector() const;

      // Sobrescrituras de los métodos virtuales puros de Video
    void mostrarInfo() const override;
    float getCalif() const override;
    void setCalif(int valor) override;
};
