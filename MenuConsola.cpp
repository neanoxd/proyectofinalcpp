#include "GestorXML.hpp"
#include "MenuConsola.hpp"

#include "tiposAudio.hpp"

#include <iostream>
#include <limits>

MenuConsola::MenuConsola(Biblioteca& biblioteca)
    : biblioteca(biblioteca)
{
}

void MenuConsola::mostrarOpciones() const
{
    std::cout << "\n--- BIBLIOTECA DE AUDIO ---\n";
    std::cout << "1. Agregar audio\n";
    std::cout << "2. Mostrar biblioteca\n";
    std::cout << "3. Buscar por ID\n";
    std::cout << "4. Eliminar por ID\n";
    std::cout << "5. Agregar audio a Lista de Reproduccion\n";
    std::cout << "6. Reproducir Lista completa\n";
    std::cout << "7. Guardar Lista en XML\n";
    std::cout << "8. Cargar Lista desde XML\n";
    std::cout << "0. Salir\n";
}

int MenuConsola::leerEntero(const char* mensaje) const
{
    int valor;

    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valor;
        }

        std::cout << "Ingrese un numero valido.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string MenuConsola::leerTexto(const char* mensaje) const
{
    std::string texto;
    std::cout << mensaje;
    std::getline(std::cin, texto);
    return texto;
}

void MenuConsola::agregarAudio()
{
    std::cout << "\nTipo de audio:\n";
    std::cout << "1. Cancion de estudio\n";
    std::cout << "2. Cancion en vivo\n";
    std::cout << "3. Podcast\n";
    std::cout << "4. Audiolibro\n";

    const int tipo = leerEntero("Opcion: ");
    const int id = leerEntero("ID: ");
    const std::string titulo = leerTexto("Titulo: ");
    const int duracion = leerEntero("Duracion en segundos: ");
    const std::string ruta = leerTexto("Ruta del archivo: ");

    Audio* nuevoAudio = nullptr;

    switch (tipo) {
        case 1: {
            const std::string album = leerTexto("Album: ");
            const std::string productor = leerTexto("Productor: ");
            nuevoAudio = new CancionEstudio(id, titulo, duracion, album, productor, ruta);
            break;
        }
        case 2: {
            const std::string lugar = leerTexto("Lugar: ");
            const std::string fecha = leerTexto("Fecha (DD-MM-AAAA): ");
            nuevoAudio = new CancionEnVivo(id, titulo, duracion, lugar, fecha, ruta);
            break;
        }
        case 3: {
            const std::string invitado = leerTexto("Invitado: ");
            const std::string tema = leerTexto("Tema: ");
            nuevoAudio = new Podcast(id, titulo, duracion, invitado, tema, ruta);
            break;
        }
        case 4: {
            const std::string narrador = leerTexto("Narrador: ");
            const int capitulos = leerEntero("Total de capitulos: ");
            nuevoAudio = new Audiolibro(id, titulo, duracion, narrador, capitulos, ruta);
            break;
        }
        default:
            std::cout << "Tipo de audio no valido.\n";
            return;
    }

    if (biblioteca.buscarPorId(id) != nullptr) {
        std::cout << "Ya existe un audio con ese ID.\n";
        delete nuevoAudio;
        return;
    }

    if (biblioteca.agregar(nuevoAudio)) {
        std::cout << "Audio agregado correctamente.\n";
    } else {
        delete nuevoAudio;
        std::cout << "No se pudo agregar el audio.\n";
    }
}

void MenuConsola::buscarAudio() const
{
    const int id = leerEntero("ID a buscar: ");
    Audio* audio = biblioteca.buscarPorId(id);

    if (audio == nullptr) {
        std::cout << "No se encontro el audio.\n";
        return;
    }

    std::cout << *audio << '\n';
}

void MenuConsola::eliminarAudio()
{
    const int id = leerEntero("ID a eliminar: ");

    if (biblioteca.eliminarPorId(id)) {
        std::cout << "Audio eliminado correctamente.\n";
    } else {
        std::cout << "No se encontro el audio.\n";
    }
}

void MenuConsola::ejecutar()
{
    int opcion;

    do {
        mostrarOpciones();
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1:
                agregarAudio();
                break;
            case 2:
                biblioteca.mostrar();
                break;
            case 3:
                buscarAudio();
                break;
            case 4:
                eliminarAudio();
                break;
            case 5:
                agregarALista();
                break;
            case 6:
                reproducirLista();
                break;
            case 7:
                guardarXML();
                break;
            case 8:
                cargarXML();
                break;
            case 0:
                std::cout << "Hasta luego.\n";
                break;
            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    } while (opcion != 0);
}

void MenuConsola::agregarALista()
{
    const int id = leerEntero("ID del audio a agregar a la lista: ");
    Audio* audio = biblioteca.buscarPorId(id);

    if (audio != nullptr) {
        lista.agregarFinal(audio);
        std::cout << "Audio agregado a la lista de reproduccion.\n";
    } else {
        std::cout << "No se encontro un audio con ese ID en la biblioteca general.\n";
    }
}

void MenuConsola::reproducirLista()
{
    if (lista.estaVacia()) {
        std::cout << "La lista de reproduccion esta vacia.\n";
        return;
    }

    NodoAudio* actual = lista.getPrimero();
    do {
        actual->pista->reproducir();
        actual = actual->siguiente;
    } while (actual != lista.getPrimero());
}

void MenuConsola::guardarXML()
{
    const std::string ruta = leerTexto("Ruta para guardar (ej. biblioteca.xml): ");
    GestorXML gestor;

    if (gestor.guardar(lista, ruta)) {
        std::cout << "XML guardado con exito.\n";
    }
}

void MenuConsola::cargarXML()
{
    const std::string ruta = leerTexto("Ruta para cargar (ej. biblioteca.xml): ");
    GestorXML gestor;

    if (gestor.cargar(lista, ruta)) {
        std::cout << "XML cargado con exito en la lista de reproduccion.\n";
    }
}
