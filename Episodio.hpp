#pragma once

#include "Video.hpp"
#include "Calificacion.hpp"
#include <string>

using namespace std;

// Episodio ES-UN Video (herencia).
// Ademas tiene titulo, temporada y una Calificacion (composicion).
// El "nombre" heredado de Video se usa igual al titulo del episodio.
class Episodio : public Video {
private:
    string titulo;
    string temporada;
    Calificacion calif;

public:
    Episodio();
    Episodio(string id, string titulo, string duracion, Genero genero,
             string temporada, int valorCalif);

    string getTitulo() const;
    string getTemporada() const;

    // Sobreescritura de los metodos de Video.
    void mostrarInfo() const override;
    float getCalif() const override;
    void setCalif(int valor) override;
};
