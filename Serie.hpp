#pragma once

#include <string>
#include <vector> //// Necesita vector para guardar múltiples episodios
#include "Episodio.hpp"

using namespace std;

class Serie {
private:
    string id;
    string nombre;
    int temporadas;
    vector<Episodio*> episodios;// AGREGACIÓN: Un vector de punteros a Episodio
                                    // Esto significa: "Una Serie CONTIENE MUCHOS Episodios

public:
    Serie();
    Serie(string id, string nombre, int temporadas);
    ~Serie();

    string getId() const;
    string getNombre() const;
    int getTemporadas() const;
    const vector<Episodio*>& getEpisodios() const;

    void agregarEpisodio(Episodio* e);

    void mostrarInfo() const;
    void mostrarInfo(bool conEpisodios) const;        // sobrecarga: muestra info y opcionalmente los episodios
    void mostrarEpisodios() const;
    void mostrarEpisodiosPorCalif(int valor) const;
};
