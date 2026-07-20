#ifndef MENU_CONSOLA_HPP
#define MENU_CONSOLA_HPP

#include "Biblioteca.hpp"
#include "ListaReproduccion.hpp"
#include <string>

class MenuConsola {
private:
    Biblioteca& biblioteca;
    ListaReproduccion lista;

    void mostrarOpciones() const;
    void agregarAudio();
    void buscarAudio() const;
    void eliminarAudio();

    void agregarALista();
    void reproducirLista();
    void guardarXML();
    void cargarXML();

    int leerEntero(const char* mensaje) const;
    std::string leerTexto(const char* mensaje) const;

public:
    explicit MenuConsola(Biblioteca& biblioteca);

    void ejecutar();
};

#endif
