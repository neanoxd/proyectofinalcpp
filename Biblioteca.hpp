#ifndef BIBLIOTECA_HPP
#define BIBLIOTECA_HPP

#include "audio.hpp"

// Esta clase es propietaria de los objetos Audio que recibe con agregar().
// Por ello, no se deben insertar los mismos punteros en otra clase que tambien
// los libere, como ListaReproduccion en su implementacion actual.
class Biblioteca {
private:
    Audio** pistas;
    int cantidad;
    int capacidad;

    bool ampliarCapacidad();

public:
    explicit Biblioteca(int capacidadInicial = 4);
    ~Biblioteca();

    // Se deshabilita la copia para evitar que dos objetos eliminen los mismos Audio*.
    Biblioteca(const Biblioteca&) = delete;
    Biblioteca& operator=(const Biblioteca&) = delete;

    bool agregar(Audio* nuevaPista);
    Audio* obtener(int indice) const;
    Audio* buscarPorId(int id) const;
    bool eliminarPorId(int id);

    int getCantidad() const;
    int getCapacidad() const;
    bool estaVacia() const;

    void mostrar() const;
    void vaciar();
};

#endif
