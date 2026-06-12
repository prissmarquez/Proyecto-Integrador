#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "Pelicula.hpp"
#include "Serie.hpp"
#include "Episodio.hpp"
#include "Video.hpp"
#include "Genero.hpp"

using namespace std;

vector<string> dividirLinea(const string& linea, char delim) {
    vector<string> partes;
    stringstream ss(linea);
    string parte;
    while (getline(ss, parte, delim)) {
        partes.push_back(parte);
    }
    return partes;
}

void cargarArchivo(const string& nombreArchivo,
                   vector<Pelicula*>& peliculas,
                   vector<Serie*>& series,
                   vector<Video*>& videos) {
    for (unsigned int i = 0; i < peliculas.size(); i++) delete peliculas[i];
    peliculas.clear();
    for (unsigned int i = 0; i < series.size(); i++) delete series[i];
    series.clear();
    videos.clear();

    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cout << "Error: no se pudo abrir \"" << nombreArchivo << "\".\n";
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty() || linea[0] == '#') continue;
        vector<string> p = dividirLinea(linea, ',');
        if (p.empty()) continue;

        if (p[0] == "PELICULA" && p.size() >= 7) {
            //crea un objeto dicamicamente en la memoria
            //pel es un puntero.
            Pelicula* pel = new Pelicula(p[1], p[2], p[3],
                                         Genero(p[4]), p[5], stoi(p[6]));
            peliculas.push_back(pel);
            videos.push_back(pel);

        } else if (p[0] == "SERIE" && p.size() >= 4) {
            Serie* s = new Serie(p[1], p[2], stoi(p[3]));
            series.push_back(s);

        } else if (p[0] == "EPISODIO" && p.size() >= 8) {
            Serie* serieTarget = nullptr;
            for (unsigned int i = 0; i < series.size(); i++) {
                if (series[i]->getId() == p[1]) {
                    serieTarget = series[i];
                    break;
                }
            }
            if (serieTarget) {
                Episodio* ep = new Episodio(p[2], p[3], p[4],
                                             Genero(p[5]), p[6], stoi(p[7]));
                serieTarget->agregarEpisodio(ep);
                videos.push_back(ep);
            } else {
                cout << "Aviso: serie \"" << p[1] << "\" no encontrada para episodio \"" << p[3] << "\".\n";
            }
        }
    }
    archivo.close();

    cout << "Carga exitosa: " << peliculas.size() << " pelicula(s), "
         << series.size() << " serie(s), "
         << videos.size() << " video(s) en total.\n";
}

void mostrarVideosPorCalifOGenero(const vector<Video*>& videos) {
    int opcion;
    cout << "  Filtrar por:\n";
    cout << "    1) Calificacion\n";
    cout << "    2) Genero\n";
    cout << "  Opcion: ";
    cin >> opcion;
    cin.ignore();

    if (opcion == 1) {
        int calif;
        cout << "  Calificacion a buscar (1-5): ";
        cin >> calif;
        cin.ignore();
        cout << "\nVideos con calificacion " << calif << ":\n\n";
        bool encontrado = false;
        for (unsigned int i = 0; i < videos.size(); i++) {
            if ((int)videos[i]->getCalif() == calif) {
                videos[i]->mostrarInfo();
                encontrado = true;
            }
        }
        if (!encontrado) cout << "No se encontraron videos con calificacion " << calif << ".\n";

    } else if (opcion == 2) {
        string genero;
        cout << "  Genero a buscar: ";
        getline(cin, genero);
        cout << "\nVideos del genero \"" << genero << "\":\n\n";
        bool encontrado = false;
        for (unsigned int i = 0; i < videos.size(); i++) {
            if (videos[i]->getGenero().getNombre() == genero) {
                videos[i]->mostrarInfo();
                encontrado = true;
            }
        }
        if (!encontrado) cout << "No se encontraron videos del genero \"" << genero << "\".\n";
    } else {
        cout << "Opcion invalida.\n";
    }
}

void mostrarEpisodiosDeSerie(const vector<Serie*>& series) {
    string nombreSerie;
    cout << "  Nombre de la serie: ";
    cin.ignore();
    getline(cin, nombreSerie);

    int calif;
    cout << "  Calificacion a buscar (1-5): ";
    cin >> calif;
    cin.ignore();

    Serie* serieTarget = nullptr;
    for (unsigned int i = 0; i < series.size(); i++) {
        if (series[i]->getNombre() == nombreSerie) {
            serieTarget = series[i];
            break;
        }
    }
    if (!serieTarget) {
        cout << "Serie \"" << nombreSerie << "\" no encontrada.\n";
        return;
    }
    serieTarget->mostrarEpisodiosPorCalif(calif);
}

void mostrarPeliculasPorCalif(const vector<Pelicula*>& peliculas) {
    int calif;
    cout << "  Calificacion a buscar (1-5): ";
    cin >> calif;
    cin.ignore();
    cout << "\nPeliculas con calificacion " << calif << ":\n\n";
    bool encontrado = false;
    for (unsigned int i = 0; i < peliculas.size(); i++) {
        if ((int)peliculas[i]->getCalif() == calif) {
            peliculas[i]->mostrarInfo();
            encontrado = true;
        }
    }
    if (!encontrado) cout << "No se encontraron peliculas con calificacion " << calif << ".\n";
}

void calificarVideo(vector<Video*>& videos) {
    string titulo;
    cout << "  Titulo del video: ";
    cin.ignore();
    getline(cin, titulo);

    int valor;
    cout << "  Calificacion (1-5): ";
    cin >> valor;
    cin.ignore();

    if (valor < 1 || valor > 5) {
        cout << "Calificacion invalida. Debe estar entre 1 y 5.\n";
        return;
    }

    bool encontrado = false;
    for (unsigned int i = 0; i < videos.size(); i++) {
        if (videos[i]->getNombre() == titulo) {
            videos[i]->setCalif(valor);
            cout << "\"" << titulo << "\" calificado con " << valor << "/5.\n";
            encontrado = true;
            break;
        }
    }
    if (!encontrado) cout << "Video \"" << titulo << "\" no encontrado.\n";
}

int main() {
    vector<Pelicula*> peliculas;
    vector<Serie*> series;
    vector<Video*> videos; //no guardan objetos, si no punteros a objetos, para poder usar polimorfismo
    //y guardar tanto peliculas como episodios

    int opcion;
    do {
        cout << "\n Menu: \n";
        cout << "1. Cargar archivo de datos\n";
        cout << "2. Mostrar videos por calificacion o genero\n";
        cout << "3. Mostrar episodios de una serie por calificacion\n";
        cout << "4. Mostrar peliculas por calificacion\n";
        cout << "5. Calificar un video\n";
        cout << "6. Mostrar series\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: {
                string nombreArchivo;
                cout << "  Nombre del archivo: ";
                cin >> nombreArchivo;
                cargarArchivo(nombreArchivo, peliculas, series, videos);
                break;
            }
            case 2:
                if (videos.empty()) { cout << "Primero cargue un archivo de datos.\n"; break; }
                mostrarVideosPorCalifOGenero(videos);
                break;
            case 3:
                if (series.empty()) { cout << "Primero cargue un archivo de datos.\n"; break; }
                mostrarEpisodiosDeSerie(series);
                break;
            case 4:
                if (peliculas.empty()) { cout << "Primero cargue un archivo de datos.\n"; break; }
                mostrarPeliculasPorCalif(peliculas);
                break;
            case 5:
                if (videos.empty()) { cout << "Primero cargue un archivo de datos.\n"; break; }
                calificarVideo(videos);
                break;
            case 6: {
                if (series.empty()) { cout << "Primero cargue un archivo de datos.\n"; break; }
                char resp;
                cout << "  Mostrar episodios de cada serie? (s/n): ";
                cin >> resp;
                cin.ignore();
                bool conEp = (resp == 's' || resp == 'S');
                //el elemento número i del vector
                for (unsigned int i = 0; i < series.size(); i++) {
                    //ve al objeto al que apunta este puntero
                    series[i]->mostrarInfo(conEp);
                }
                break;
            }
            case 0:
                cout << "Hasta luego.\n";
                break;
            default:
                cout << "Opcion invalida. Intente de nuevo.\n";
                cin.clear();
        }
    } while (opcion != 0);

    for (unsigned int i = 0; i < series.size(); i++) delete series[i];
    for (unsigned int i = 0; i < peliculas.size(); i++) delete peliculas[i];

    return 0;
}
