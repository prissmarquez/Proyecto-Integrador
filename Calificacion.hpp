#pragma once

#include <string>

class Calificacion {
private:
    int valor;
    std::string idVideo;

public:
    Calificacion();
    Calificacion(int valor, std::string idVideo);

    int getValor() const;
    std::string getIdVideo() const;

    void setValor(int valor);
    void setIdVideo(std::string idVideo);

    bool operator==(const Calificacion& otra) const;
    bool operator<(const Calificacion& otra) const;
};