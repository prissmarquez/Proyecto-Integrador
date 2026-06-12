#pragma once

#include <string>

using namespace std;

class Calificacion {
private:
    int valor; // numero de calificacion (1 a 5)
    string idVideo; // id del video al que se le asigna la calificacion

public:
    Calificacion();
    Calificacion(int valor, string idVideo);

    int getValor() const;
    string getIdVideo() const;

    void setValor(int valor);
    void setIdVideo(string idVideo);

    //sobrecarga de operadores para comparar calificaciones
    bool operator==(const Calificacion& otra) const;
    bool operator<(const Calificacion& otra) const;
};