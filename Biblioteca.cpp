#include "Biblioteca.hpp"

#include <iostream>

Biblioteca::Biblioteca(int capacidadInicial)
    : pistas(nullptr), cantidad(0), capacidad(capacidadInicial > 0 ? capacidadInicial : 1)
{
    pistas = new Audio*[capacidad];

    for (int i = 0; i < capacidad; ++i) {
        pistas[i] = nullptr;
    }
}

Biblioteca::~Biblioteca()
{
    vaciar();
    delete[] pistas;
    pistas = nullptr;
    capacidad = 0;
}

bool Biblioteca::ampliarCapacidad()
{
    const int nuevaCapacidad = capacidad * 2;
    Audio** nuevasPistas = new Audio*[nuevaCapacidad];

    for (int i = 0; i < nuevaCapacidad; ++i) {
        nuevasPistas[i] = nullptr;
    }

    for (int i = 0; i < cantidad; ++i) {
        nuevasPistas[i] = pistas[i];
    }

    // Los Audio no se eliminan aqui: solo se reemplaza el arreglo de punteros.
    delete[] pistas;
    pistas = nuevasPistas;
    capacidad = nuevaCapacidad;

    return true;
}

bool Biblioteca::agregar(Audio* nuevaPista)
{
    if (nuevaPista == nullptr) {
        return false;
    }

    for (int i = 0; i < cantidad; ++i) {
        if (pistas[i] == nuevaPista) {
            return false;
        }
    }

    if (cantidad == capacidad && !ampliarCapacidad()) {
        return false;
    }

    pistas[cantidad] = nuevaPista;
    ++cantidad;
    return true;
}

Audio* Biblioteca::obtener(int indice) const
{
    if (indice < 0 || indice >= cantidad) {
        return nullptr;
    }

    return pistas[indice];
}

Audio* Biblioteca::buscarPorId(int id) const
{
    for (int i = 0; i < cantidad; ++i) {
        if (pistas[i]->getId() == id) {
            return pistas[i];
        }
    }

    return nullptr;
}

bool Biblioteca::eliminarPorId(int id)
{
    for (int i = 0; i < cantidad; ++i) {
        if (pistas[i]->getId() == id) {
            delete pistas[i];

            for (int j = i; j < cantidad - 1; ++j) {
                pistas[j] = pistas[j + 1];
            }

            --cantidad;
            pistas[cantidad] = nullptr;
            return true;
        }
    }

    return false;
}

int Biblioteca::getCantidad() const
{
    return cantidad;
}

int Biblioteca::getCapacidad() const
{
    return capacidad;
}

bool Biblioteca::estaVacia() const
{
    return cantidad == 0;
}

void Biblioteca::mostrar() const
{
    if (estaVacia()) {
        std::cout << "La biblioteca esta vacia.\n";
        return;
    }

    for (int i = 0; i < cantidad; ++i) {
        std::cout << *pistas[i] << '\n';
    }
}

void Biblioteca::vaciar()
{
    for (int i = 0; i < cantidad; ++i) {
        delete pistas[i];
        pistas[i] = nullptr;
    }

    cantidad = 0;
}
