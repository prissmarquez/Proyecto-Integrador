#pragma once

#include <string>
#include <vector> //// Necesita vector para guardar múltiples episodios
#include "Episodio.hpp"


class Serie {
private:
    std::string id;
    std::string nombre;
    int temporadas;
    std::vector<Episodio*> episodios;// AGREGACIÓN: Un vector de punteros a Episodio
                                    // Esto significa: "Una Serie CONTIENE MUCHOS Episodios

public:
    Serie();
    Serie(std::string id, std::string nombre, int temporadas);
    ~Serie();

    std::string getId() const;
    std::string getNombre() const;
    int getTemporadas() const;
    const std::vector<Episodio*>& getEpisodios() const;

    void agregarEpisodio(Episodio* e);

    void mostrarInfo() const;
    void mostrarInfo(bool conEpisodios) const;        // sobrecarga: muestra info y opcionalmente los episodios
    void mostrarEpisodios() const;
    void mostrarEpisodiosPorCalif(int valor) const;
};
