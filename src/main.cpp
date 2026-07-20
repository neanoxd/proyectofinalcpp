#include "Biblioteca.hpp"
#include "MenuConsola.hpp"

int main()
{
    Biblioteca biblioteca;
    MenuConsola menu(biblioteca);
    menu.ejecutar();

    return 0;
}
