#pragma once

#include "Video.hpp"
#include "Calificacion.hpp"
#include <string>

// Episodio ES-UN Video (herencia).
// Ademas tiene titulo, temporada y una Calificacion (composicion).
// El "nombre" heredado de Video se usa igual al titulo del episodio.
class Episodio : public Video {
private:
    std::string titulo;
    std::string temporada;
    Calificacion calif;

public:
    Episodio();
    Episodio(std::string id, std::string titulo, std::string duracion, Genero genero,
             std::string temporada, int valorCalif);

    std::string getTitulo() const;
    std::string getTemporada() const;

    // Sobreescritura de los metodos de Video.
    void mostrarInfo() const override;
    float getCalif() const override;
    void setCalif(int valor) override;
};
