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


std::vector<std::string> dividirLinea(const std::string& linea, char delim) {
    std::vector<std::string> partes;
    std::stringstream ss(linea);
    std::string parte;
    while (std::getline(ss, parte, delim)) {
        partes.push_back(parte);
    }
    return partes;
}

void cargarArchivo(const std::string& nombreArchivo,
                   std::vector<Pelicula*>& peliculas,
                   std::vector<Serie*>& series,
                   std::vector<Video*>& videos) {
    for (unsigned int i = 0; i < peliculas.size(); i++) delete peliculas[i];
    peliculas.clear();
    for (unsigned int i = 0; i < series.size(); i++) delete series[i];
    series.clear();
    videos.clear();

    std::ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        std::cout << "Error: no se pudo abrir \"" << nombreArchivo << "\".\n";
        return;
    }

    std::string linea;
    while (std::getline(archivo, linea)) {
        if (linea.empty() || linea[0] == '#') continue;
        std::vector<std::string> p = dividirLinea(linea, ',');
        if (p.empty()) continue;

        if (p[0] == "PELICULA" && p.size() >= 7) {
            Pelicula* pel = new Pelicula(p[1], p[2], p[3],
                                         Genero(p[4]), p[5], std::stoi(p[6]));
            peliculas.push_back(pel);
            videos.push_back(pel);

        } else if (p[0] == "SERIE" && p.size() >= 4) {
            Serie* s = new Serie(p[1], p[2], std::stoi(p[3]));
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
                                             Genero(p[5]), p[6], std::stoi(p[7]));
                serieTarget->agregarEpisodio(ep);
                videos.push_back(ep);
            } else {
                std::cout << "Aviso: serie \"" << p[1] << "\" no encontrada para episodio \"" << p[3] << "\".\n";
            }
        }
    }
    archivo.close();

    std::cout << "Carga exitosa: " << peliculas.size() << " pelicula(s), "
              << series.size() << " serie(s), "
              << videos.size() << " video(s) en total.\n";
}

void mostrarVideosPorCalifOGenero(const std::vector<Video*>& videos) {
    int opcion;
    std::cout << "  Filtrar por:\n";
    std::cout << "    1) Calificacion\n";
    std::cout << "    2) Genero\n";
    std::cout << "  Opcion: ";
    std::cin >> opcion;
    std::cin.ignore();

    if (opcion == 1) {
        int calif;
        std::cout << "  Calificacion a buscar (1-5): ";
        std::cin >> calif;
        std::cin.ignore();
        std::cout << "\nVideos con calificacion " << calif << ":\n\n";
        bool encontrado = false;
        for (unsigned int i = 0; i < videos.size(); i++) {
            if ((int)videos[i]->getCalif() == calif) {
                videos[i]->mostrarInfo();
                encontrado = true;
            }
        }
        if (!encontrado) std::cout << "No se encontraron videos con calificacion " << calif << ".\n";

    } else if (opcion == 2) {
        std::string genero;
        std::cout << "  Genero a buscar: ";
        std::getline(std::cin, genero);
        std::cout << "\nVideos del genero \"" << genero << "\":\n\n";
        bool encontrado = false;
        for (unsigned int i = 0; i < videos.size(); i++) {
            if (videos[i]->getGenero().getNombre() == genero) {
                videos[i]->mostrarInfo();
                encontrado = true;
            }
        }
        if (!encontrado) std::cout << "No se encontraron videos del genero \"" << genero << "\".\n";
    } else {
        std::cout << "Opcion invalida.\n";
    }
}

void mostrarEpisodiosDeSerie(const std::vector<Serie*>& series) {
    std::string nombreSerie;
    std::cout << "  Nombre de la serie: ";
    std::cin.ignore();
    std::getline(std::cin, nombreSerie);

    int calif;
    std::cout << "  Calificacion a buscar (1-5): ";
    std::cin >> calif;
    std::cin.ignore();

    Serie* serieTarget = nullptr;
    for (unsigned int i = 0; i < series.size(); i++) {
        if (series[i]->getNombre() == nombreSerie) {
            serieTarget = series[i];
            break;
        }
    }
    if (!serieTarget) {
        std::cout << "Serie \"" << nombreSerie << "\" no encontrada.\n";
        return;
    }
    serieTarget->mostrarEpisodiosPorCalif(calif);
}

void mostrarPeliculasPorCalif(const std::vector<Pelicula*>& peliculas) {
    int calif;
    std::cout << "  Calificacion a buscar (1-5): ";
    std::cin >> calif;
    std::cin.ignore();
    std::cout << "\nPeliculas con calificacion " << calif << ":\n\n";
    bool encontrado = false;
    for (unsigned int i = 0; i < peliculas.size(); i++) {
        if ((int)peliculas[i]->getCalif() == calif) {
            peliculas[i]->mostrarInfo();
            encontrado = true;
        }
    }
    if (!encontrado) std::cout << "No se encontraron peliculas con calificacion " << calif << ".\n";
}

void calificarVideo(std::vector<Video*>& videos) {
    std::string titulo;
    std::cout << "  Titulo del video: ";
    std::cin.ignore();
    std::getline(std::cin, titulo);

    int valor;
    std::cout << "  Calificacion (1-5): ";
    std::cin >> valor;
    std::cin.ignore();

    if (valor < 1 || valor > 5) {
        std::cout << "Calificacion invalida. Debe estar entre 1 y 5.\n";
        return;
    }

    bool encontrado = false;
    for (unsigned int i = 0; i < videos.size(); i++) {
        if (videos[i]->getNombre() == titulo) {
            videos[i]->setCalif(valor);
            std::cout << "\"" << titulo << "\" calificado con " << valor << "/5.\n";
            encontrado = true;
            break;
        }
    }
    if (!encontrado) std::cout << "Video \"" << titulo << "\" no encontrado.\n";
}

int main() {
    std::vector<Pelicula*> peliculas;
    std::vector<Serie*> series;
    std::vector<Video*> videos;

    int opcion;
    do {
        std::cout << "\n Menu: \n";
        std::cout << "1. Cargar archivo de datos\n";
        std::cout << "2. Mostrar videos por calificacion o genero\n";
        std::cout << "3. Mostrar episodios de una serie por calificacion\n";
        std::cout << "4. Mostrar peliculas por calificacion\n";
        std::cout << "5. Calificar un video\n";
        std::cout << "6. Mostrar series\n";
        std::cout << "0. Salir\n";
        std::cout << "Opcion: ";
        std::cin >> opcion;

        switch (opcion) {
            case 1: {
                std::string nombreArchivo;
                std::cout << "  Nombre del archivo: ";
                std::cin >> nombreArchivo;
                cargarArchivo(nombreArchivo, peliculas, series, videos);
                break;
            }
            case 2:
                if (videos.empty()) { std::cout << "Primero cargue un archivo de datos.\n"; break; }
                mostrarVideosPorCalifOGenero(videos);
                break;
            case 3:
                if (series.empty()) { std::cout << "Primero cargue un archivo de datos.\n"; break; }
                mostrarEpisodiosDeSerie(series);
                break;
            case 4:
                if (peliculas.empty()) { std::cout << "Primero cargue un archivo de datos.\n"; break; }
                mostrarPeliculasPorCalif(peliculas);
                break;
            case 5:
                if (videos.empty()) { std::cout << "Primero cargue un archivo de datos.\n"; break; }
                calificarVideo(videos);
                break;
            case 6: {
                if (series.empty()) { std::cout << "Primero cargue un archivo de datos.\n"; break; }
                char resp;
                std::cout << "  Mostrar episodios de cada serie? (s/n): ";
                std::cin >> resp;
                std::cin.ignore();
                bool conEp = (resp == 's' || resp == 'S');
                for (unsigned int i = 0; i < series.size(); i++) {
                    series[i]->mostrarInfo(conEp);
                }
                break;
            }
            case 0:
                std::cout << "Hasta luego.\n";
                break;
            default:
                std::cout << "Opcion invalida. Intente de nuevo.\n";
                std::cin.clear();
        }
    } while (opcion != 0);

    for (unsigned int i = 0; i < series.size(); i++) delete series[i];
    for (unsigned int i = 0; i < peliculas.size(); i++) delete peliculas[i];

    return 0;
}
