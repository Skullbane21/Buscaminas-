#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

#define REINICIAR       "\033[0m"
#define NEGRILLA        "\033[1m"
#define ROJO            "\033[31m"
#define VERDE           "\033[32m"
#define AMARILLO        "\033[33m"
#define AZUL            "\033[34m"
#define MAGENTA         "\033[35m"
#define CIAN            "\033[36m"
#define BLANCO          "\033[37m"
#define BG_ROJO         "\033[41m"
#define BG_VERDE        "\033[42m"

void menu() {
    cout << CIAN << NEGRILLA;
    cout << "   =============================================================================\n";
    cout << "       ____  _   _ ____   ____    _    __  __ ___ _   _    _    ____   \n";
    cout << "      | __ )| | | / ___| / ___|  / \\  |  \\/  |_ _| \\ | |  / \\  / ___|  \n";
    cout << "      |  _ \\| | | \\___ \\| |     / _ \\ | |\\/| || ||  \\| | / _ \\ \\___ \\  \n";
    cout << "      | |_) | |_| |___) | |___ / ___ \\| |  | || || |\\  |/ ___ \\ ___) | \n";
    cout << "      |____/ \\___/|____/ \\____/_/   \\_\\_|  |_|___|_| \\_/_/   \\_\\____/  ++\n";
    cout << "   =============================================================================\n" << REINICIAR;
    cout << AMARILLO << NEGRILLA << "             [Proyecto Final - Programacion de Computadores UNAL]               \n\n" << REINICIAR;

    cout << CIAN << "   +---------------------------------------------------------------------------+\n" << REINICIAR;
    cout << CIAN << "   |" << BLANCO << NEGRILLA << "                              MENU PRINCIPAL                               " << CIAN << "|\n" << REINICIAR;
    cout << CIAN << "   +---------------------------------------------------------------------------+\n" << REINICIAR;
    cout << CIAN << "   |  " << VERDE   << NEGRILLA << "[1]" << REINICIAR << "  Nueva Partida - Facil          " << BLANCO << "( 8x8   |  10 Minas )" << CIAN << "                |\n";
    cout << CIAN << "   |  " << AMARILLO  << NEGRILLA << "[2]" << REINICIAR << "  Nueva Partida - Medio          " << BLANCO << "( 16x16 |  40 Minas )" << CIAN << "                |\n";
    cout << CIAN << "   |  " << ROJO     << NEGRILLA << "[3]" << REINICIAR << "  Nueva Partida - Personalizada  " << BLANCO << "( Filas x Cols x Minas )" << CIAN << "             |\n";
    cout << CIAN << "   |  " << AZUL    << NEGRILLA << "[4]" << REINICIAR << "  Cargar Partida Guardada        " << BLANCO << "( partida_guardada.txt )" << CIAN << "             |\n";
    cout << CIAN << "   |  " << MAGENTA << NEGRILLA << "[5]" << REINICIAR << "  Salon de la Fama / Records     " << BLANCO << "( Top 5 Mejores Tiempos )" << CIAN << "            |\n";
    cout << CIAN << "   |  " << BLANCO   << NEGRILLA << "[6]" << REINICIAR << "  Salir del Juego                                                     " << CIAN << "|\n";
    cout << CIAN << "   +---------------------------------------------------------------------------+\n" << REINICIAR;
    cout << NEGRILLA << "\n   >>> Seleccione una opcion [1-6]: " << REINICIAR;
}

int main() {
    srand(time(NULL));
    int opcion = 0;

    do {
        menu();
        if (!(cin >> opcion)) {
            cin.clear();
            string descarte;
            cin >> descarte;
            cout << "Entrada invalida. Ingrese un numero.\n";
            continue;
        }

    }while (opcion != 6);

    return 0;
}
