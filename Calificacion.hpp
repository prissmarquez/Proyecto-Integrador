#pragma once

#include <string>

class Calificacion {
private:
    int valor; // numero de calificacion (1 a 5)
    std::string idVideo; // id del video al que se le asigna la calificacion

public:
    Calificacion();
    Calificacion(int valor, std::string idVideo);

    int getValor() const;
    std::string getIdVideo() const;

    void setValor(int valor);
    void setIdVideo(std::string idVideo);

    //sobrecarga de operadores para comparar calificaciones
    bool operator==(const Calificacion& otra) const;
    bool operator<(const Calificacion& otra) const;
};