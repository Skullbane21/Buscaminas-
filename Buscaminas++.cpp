#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

using namespace std;

// Colores ANSI para consola
#define RESET    "\033[0m"
#define BOLD     "\033[1m"
#define RED      "\033[31m"
#define GREEN    "\033[32m"
#define YELLOW   "\033[33m"
#define BLUE     "\033[34m"
#define MAGENTA  "\033[35m"
#define CYAN     "\033[36m"
#define WHITE    "\033[37m"
#define BG_RED   "\033[41m"
#define BG_GREEN "\033[42m"

struct Record {
    string nombre;
    int tiempoSegundos;
    string dificultad;
};

// Motor y sonidos con miniaudio
ma_engine gEngine;
ma_sound sndMenuInicio;
ma_sound sndSeleccion;
ma_sound sndRevelar;
ma_sound sndBandera;
ma_sound sndVictoria;
ma_sound sndDerrota;

bool gEngineListo = false;
bool gMenuInicioCargado = false;
bool gSeleccionCargado = false;
bool gRevelarCargado = false;
bool gBanderaCargado = false;
bool gVictoriaCargado = false;
bool gDerrotaCargado = false;

bool cargarEfecto(const char* ruta, ma_sound* sonido) {
    if (!gEngineListo) return false;
    return ma_sound_init_from_file(&gEngine, ruta, 0, NULL, NULL, sonido) == MA_SUCCESS;
}

void inicializarAudio() {
    if (ma_engine_init(NULL, &gEngine) != MA_SUCCESS) {
        gEngineListo = false;
        return;
    }
    gEngineListo = true;

    // Puedes usar .wav o .mp3 según los archivos que descargues
    gMenuInicioCargado = cargarEfecto("sonidos/menu_inicio.wav", &sndMenuInicio);
    gSeleccionCargado  = cargarEfecto("sonidos/seleccion.wav", &sndSeleccion);
    gRevelarCargado    = cargarEfecto("sonidos/revelar.wav", &sndRevelar);
    gBanderaCargado    = cargarEfecto("sonidos/bandera.wav", &sndBandera);
    gVictoriaCargado   = cargarEfecto("sonidos/victoria.wav", &sndVictoria);
    gDerrotaCargado    = cargarEfecto("sonidos/derrota.wav", &sndDerrota);
}

void liberarAudio() {
    if (gMenuInicioCargado) ma_sound_uninit(&sndMenuInicio);
    if (gSeleccionCargado)  ma_sound_uninit(&sndSeleccion);
    if (gRevelarCargado)    ma_sound_uninit(&sndRevelar);
    if (gBanderaCargado)    ma_sound_uninit(&sndBandera);
    if (gVictoriaCargado)   ma_sound_uninit(&sndVictoria);
    if (gDerrotaCargado)    ma_sound_uninit(&sndDerrota);
    if (gEngineListo)       ma_engine_uninit(&gEngine);
}

void reproducirEfecto(ma_sound* sonido, bool cargado) {
    if (gEngineListo && cargado) {
        ma_sound_seek_to_pcm_frame(sonido, 0);
        ma_sound_start(sonido);
    }
}

void sonidoMenuInicio() {
    reproducirEfecto(&sndMenuInicio, gMenuInicioCargado);
}

void sonidoSeleccionOpcion() {
    reproducirEfecto(&sndSeleccion, gSeleccionCargado);
}

void sonidoRevelarCasilla() {
    reproducirEfecto(&sndRevelar, gRevelarCargado);
}

void sonidoBandera() {
    reproducirEfecto(&sndBandera, gBanderaCargado);
}

void sonidoVictoria() {
    reproducirEfecto(&sndVictoria, gVictoriaCargado);
}

void sonidoDerrota() {
    reproducirEfecto(&sndDerrota, gDerrotaCargado);
}

// Prototipos de funciones
void mostrarMenu();
void inicializarMinas(int numMinas, int primerFila, int primerCol, vector<vector<int> >* minas);
void imprimirTablero(const vector<vector<char> >& visible, int minasRestantes);
void revelarRecursivo(int f, int c, const vector<vector<int> >& minas, vector<vector<char> >& visible);
bool verificarVictoria(const vector<vector<int> >& minas, const vector<vector<char> >& visible);
void guardarPartida(const string& ruta, int minasTotales, int tiempoTranscurrido,
                    const vector<vector<int> >& minas, const vector<vector<char> >& visible);
bool cargarPartida(const string& ruta, int* filas, int* cols, int* minasTotales, int* tiempoTranscurrido,
                   vector<vector<int> >* minas, vector<vector<char> >* visible);
void ordenarRecords(vector<Record>* lista);
void guardarRecord(const string& nombre, int segundos, const string& dif);
void mostrarRecords();
void jugar(int filas, int cols, int numMinas, int tiempoInicial = 0,
           vector<vector<int> >* minasCargadas = NULL, vector<vector<char> >* visibleCargado = NULL);

// 1. Funcion recursiva: despeje en cascada (Flood Fill)
void revelarRecursivo(int f, int c, const vector<vector<int> >& minas, vector<vector<char> >& visible) {
    int filas = minas.size();
    int cols = minas[0].size();

    if (f < 0 || f >= filas || c < 0 || c >= cols) return;
    if (visible[f][c] != '.' || minas[f][c] == -1) return;

    if (minas[f][c] > 0) {
        visible[f][c] = minas[f][c] + '0';
        return;
    }

    visible[f][c] = ' ';
    for (int df = -1; df <= 1; df++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (df != 0 || dc != 0) {
                revelarRecursivo(f + df, c + dc, minas, visible);
            }
        }
    }
}

// 2. Distribuye minas (protegiendo el primer clic) y calcula numeros adyacentes
void inicializarMinas(int numMinas, int primerFila, int primerCol, vector<vector<int> >* minas) {
    int filas = minas->size();
    int cols = (*minas)[0].size();

    int puestas = 0;
    while (puestas < numMinas) {
        int rFila = rand() % filas;
        int rCol = rand() % cols;
        if ((rFila == primerFila && rCol == primerCol) || (*minas)[rFila][rCol] == -1) {
            continue;
        }
        (*minas)[rFila][rCol] = -1;
        puestas++;
    }

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            if ((*minas)[i][j] == -1) continue;
            int contador = 0;
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int ni = i + di, nj = j + dj;
                    if (ni >= 0 && ni < filas && nj >= 0 && nj < cols && (*minas)[ni][nj] == -1) {
                        contador++;
                    }
                }
            }
            (*minas)[i][j] = contador;
        }
    }
}

// 3. Dibuja el tablero en consola con colores ANSI
void imprimirTablero(const vector<vector<char> >& visible, int minasRestantes) {
    int filas = visible.size();
    int cols = visible[0].size();

    cout << "\n   " << YELLOW << BOLD << "[Minas Restantes / Banderas: " << minasRestantes << "]" << RESET << "\n\n     " << CYAN << BOLD;
    for (int j = 0; j < cols; j++) {
        cout << (j < 10 ? " " : "") << j << " ";
    }
    cout << RESET << "\n    +" << CYAN;
    for (int j = 0; j < cols; j++) cout << "---";
    cout << "+" << RESET << "\n";

    for (int i = 0; i < filas; i++) {
        cout << CYAN << BOLD << (i < 10 ? "  " : " ") << i << " " << RESET << "|";
        for (int j = 0; j < cols; j++) {
            switch (visible[i][j]) {
                case '.': cout << WHITE << " - " << RESET; break;
                case 'B': cout << RED << BOLD << " P " << RESET; break;
                case ' ': cout << "   "; break;
                case '*': cout << BG_RED << WHITE << BOLD << " * " << RESET; break;
                case '1': cout << BLUE << BOLD << " 1 " << RESET; break;
                case '2': cout << GREEN << BOLD << " 2 " << RESET; break;
                case '3': cout << RED << BOLD << " 3 " << RESET; break;
                case '4': cout << MAGENTA << BOLD << " 4 " << RESET; break;
                default:  cout << YELLOW << BOLD << " " << visible[i][j] << " " << RESET; break;
            }
        }
        cout << "|\n";
    }

    cout << "    +" << CYAN;
    for (int j = 0; j < cols; j++) cout << "---";
    cout << "+" << RESET << "\n";
}

// 4. Verifica si todas las casillas seguras ya fueron descubiertas
bool verificarVictoria(const vector<vector<int> >& minas, const vector<vector<char> >& visible) {
    for (size_t i = 0; i < minas.size(); i++) {
        for (size_t j = 0; j < minas[0].size(); j++) {
            if (minas[i][j] != -1 && (visible[i][j] == '.' || visible[i][j] == 'B')) {
                return false;
            }
        }
    }
    return true;
}

// 5. Guarda el estado de la partida en un archivo de texto
void guardarPartida(const string& ruta, int minasTotales, int tiempoTranscurrido,
                    const vector<vector<int> >& minas, const vector<vector<char> >& visible) {
    ofstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        cout << RED << "\n[!] Error: No se pudo crear el archivo de guardado.\n" << RESET;
        return;
    }

    int filas = minas.size();
    int cols = minas[0].size();
    archivo << filas << " " << cols << " " << minasTotales << " " << tiempoTranscurrido << "\n";

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            archivo << minas[i][j] << (j == cols - 1 ? "" : ",");
        }
        archivo << "\n";
    }

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            char c = (visible[i][j] == ' ') ? '_' : visible[i][j];
            archivo << c << (j == cols - 1 ? "" : ",");
        }
        archivo << "\n";
    }

    archivo.close();
    cout << GREEN << BOLD << "\n[OK] Partida guardada con exito en '" << ruta << "'\n" << RESET;
}

// 6. Carga una partida guardada devolviendo sus datos mediante punteros
bool cargarPartida(const string& ruta, int* filas, int* cols, int* minasTotales, int* tiempoTranscurrido,
                   vector<vector<int> >* minas, vector<vector<char> >* visible) {
    ifstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        cout << RED << "\n[!] Error: No se encontro el archivo '" << ruta << "'\n" << RESET;
        return false;
    }

    string linea;
    if (!getline(archivo, linea)) return false;
    stringstream ssCabecera(linea);
    if (!(ssCabecera >> *filas >> *cols >> *minasTotales >> *tiempoTranscurrido) || *filas <= 0 || *cols <= 0) {
        return false;
    }

    *minas = vector<vector<int> >(*filas, vector<int>(*cols));
    *visible = vector<vector<char> >(*filas, vector<char>(*cols));

    for (int i = 0; i < *filas; i++) {
        if (!getline(archivo, linea)) return false;
        stringstream ss(linea);
        string celda;
        for (int j = 0; j < *cols; j++) {
            getline(ss, celda, ',');
            (*minas)[i][j] = atoi(celda.c_str());
        }
    }

    for (int i = 0; i < *filas; i++) {
        if (!getline(archivo, linea)) return false;
        stringstream ss(linea);
        string celda;
        for (int j = 0; j < *cols; j++) {
            getline(ss, celda, ',');
            char c = celda.empty() ? '.' : celda[0];
            (*visible)[i][j] = (c == '_') ? ' ' : c;
        }
    }

    archivo.close();
    return true;
}

// 7. Ordena los records de menor a mayor tiempo con Bubble Sort
void ordenarRecords(vector<Record>* lista) {
    size_t n = lista->size();
    if (n <= 1) return;
    for (size_t i = 0; i < n - 1; i++) {
        for (size_t j = 0; j < n - i - 1; j++) {
            if ((*lista)[j].tiempoSegundos > (*lista)[j + 1].tiempoSegundos) {
                Record temp = (*lista)[j];
                (*lista)[j] = (*lista)[j + 1];
                (*lista)[j + 1] = temp;
            }
        }
    }
}

// 8. Agrega un nuevo record al archivo historico
void guardarRecord(const string& nombre, int segundos, const string& dif) {
    ofstream salida("records.txt", ios::app);
    if (salida.is_open()) {
        salida << nombre << "," << segundos << "," << dif << "\n";
        salida.close();
    }
}

// 9. Lee, ordena y muestra el Top 5 de records
void mostrarRecords() {
    ifstream entrada("records.txt");
    if (!entrada.is_open()) {
        cout << YELLOW << "\n[i] Aun no hay records registrados en 'records.txt'.\n" << RESET;
        return;
    }

    vector<Record> lista;
    string linea;
    while (getline(entrada, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string nom, segStr, dif;
        getline(ss, nom, ',');
        getline(ss, segStr, ',');
        getline(ss, dif);

        if (!nom.empty() && !segStr.empty()) {
            Record r = {nom, atoi(segStr.c_str()), dif};
            lista.push_back(r);
        }
    }
    entrada.close();

    if (lista.empty()) {
        cout << YELLOW << "\n[i] El archivo de records no contiene datos validos.\n" << RESET;
        return;
    }

    ordenarRecords(&lista);

    cout << CYAN << BOLD
         << "\n   +============================================================+\n"
         << "   |             SALON DE LA FAMA (MEJORES TIEMPOS)             |\n"
         << "   +============================================================+\n" << RESET
         << "    " << BOLD << "Pos\tJugador\t\tTiempo (s)\tDificultad" << RESET << "\n"
         << "   --------------------------------------------------------------\n";

    size_t tope = (lista.size() < 5) ? lista.size() : 5;
    for (size_t i = 0; i < tope; i++) {
        string medalla = (i == 0 ? "[ORO]" : (i == 1 ? "[PLATA]" : (i == 2 ? "[BRONCE]" : "")));
        cout << "    " << i + 1 << ".\t" << lista[i].nombre << "\t\t"
             << lista[i].tiempoSegundos << " s\t\t" << lista[i].dificultad << " " << YELLOW << medalla << RESET << "\n";
    }
    cout << "   +============================================================+\n\n";
}

// 10. Motor principal de una partida
void jugar(int filas, int cols, int numMinas, int tiempoInicial,
           vector<vector<int> >* minasCargadas, vector<vector<char> >* visibleCargado) {
    bool primerMovimiento = (minasCargadas == NULL);
    vector<vector<int> > minas = primerMovimiento ? vector<vector<int> >(filas, vector<int>(cols, 0)) : *minasCargadas;
    vector<vector<char> > visible = primerMovimiento ? vector<vector<char> >(filas, vector<char>(cols, '.')) : *visibleCargado;

    time_t inicio = time(NULL);

    while (true) {
        int banderasPuestas = 0;
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                if (visible[i][j] == 'B') banderasPuestas++;
            }
        }

        imprimirTablero(visible, numMinas - banderasPuestas);

        cout << BOLD << "\n   +------------------ ACCIONES DE JUEGO -------------------+\n" << RESET
             << "   | " << GREEN << "r <f> <c>" << RESET << " -> Revelar casilla (Ejemplo: r 2 3)             |\n"
             << "   | " << RED << "b <f> <c>" << RESET << " -> Poner/Quitar Bandera 'P' (Ejemplo: b 2 3)      |\n"
             << "   | " << CYAN << "g" << RESET << "         -> Guardar y volver al menu                    |\n"
             << "   | " << YELLOW << "s" << RESET << "         -> Salir al menu principal                     |\n"
             << "   +--------------------------------------------------------+\n"
             << BOLD << "   >>> Ingrese comando: " << RESET;

        char accion;
        if (!(cin >> accion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        accion = tolower(accion);

        switch (accion) {
            case 's':
                sonidoSeleccionOpcion();
                cout << YELLOW << "\nRegresando al menu principal...\n" << RESET;
                return;

            case 'g':
                sonidoSeleccionOpcion();
                if (primerMovimiento) {
                    cout << YELLOW << "[!] Debes revelar al menos una casilla antes de guardar.\n" << RESET;
                    break;
                }
                guardarPartida("partida_guardada.txt", numMinas,
                               tiempoInicial + (int)(time(NULL) - inicio), minas, visible);
                return;

            case 'r':
            case 'b': {
                int f, c;
                if (!(cin >> f >> c)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << RED << "[!] Coordenadas invalidas. Deben ser numeros.\n" << RESET;
                    break;
                }

                if (f < 0 || f >= filas || c < 0 || c >= cols) {
                    cout << RED << "[!] Coordenadas fuera de rango [0 a " << filas - 1 << "][0 a " << cols - 1 << "].\n" << RESET;
                    break;
                }

                if (accion == 'b') {
                    if (visible[f][c] == '.') {
                        visible[f][c] = 'B';
                        sonidoBandera();
                    } else if (visible[f][c] == 'B') {
                        visible[f][c] = '.';
                        sonidoBandera();
                    } else {
                        cout << YELLOW << "[!] No puedes poner bandera en una casilla ya revelada.\n" << RESET;
                    }
                    break;
                }

                if (visible[f][c] == 'B') {
                    cout << YELLOW << "[!] La casilla tiene una bandera. Retirala con 'b " << f << " " << c << "'.\n" << RESET;
                    break;
                }

                if (primerMovimiento) {
                    inicializarMinas(numMinas, f, c, &minas);
                    primerMovimiento = false;
                }

                // Derrota: pisa una mina
                if (minas[f][c] == -1) {
                    for (int i = 0; i < filas; i++) {
                        for (int j = 0; j < cols; j++) {
                            if (minas[i][j] == -1) visible[i][j] = '*';
                        }
                    }
                    imprimirTablero(visible, 0);
                    sonidoDerrota();
                    cout << BG_RED << WHITE << BOLD
                         << "\n   ========================================================   " << RESET << "\n"
                         << BG_RED << WHITE << BOLD
                         << "       [X] BOOOOOM! HAS PISADO UNA MINA. FIN DE PARTIDA.      " << RESET << "\n"
                         << BG_RED << WHITE << BOLD
                         << "   ========================================================   \n" << RESET;
                    return;
                }

                // Revela casilla numerica o ejecuta cascada recursiva si es 0
                revelarRecursivo(f, c, minas, visible);
                sonidoRevelarCasilla();

                // Victoria: todas las casillas seguras descubiertas
                if (verificarVictoria(minas, visible)) {
                    int tiempoTotal = tiempoInicial + (int)(time(NULL) - inicio);
                    imprimirTablero(visible, 0);
                    sonidoVictoria();
                    cout << BG_GREEN << WHITE << BOLD
                         << "\n   ========================================================   " << RESET << "\n"
                         << BG_GREEN << WHITE << BOLD
                         << "       [VICTORIA] FELICIDADES! HAS DESPEJADO EL TABLERO.      " << RESET << "\n"
                         << BG_GREEN << WHITE << BOLD
                         << "   ========================================================   \n" << RESET
                         << GREEN << BOLD << "   Tiempo Total Registrado: " << tiempoTotal << " segundos.\n\n" << RESET
                         << BOLD << "   >>> Ingrese su nombre para el salon de la fama: " << RESET;

                    string nombreJugador;
                    cin >> nombreJugador;
                    string dif = (filas == 8 && cols == 8 && numMinas == 10) ? "Facil"
                               : (filas == 16 && cols == 16 && numMinas == 40) ? "Medio"
                               : "Personalizado";
                    guardarRecord(nombreJugador, tiempoTotal, dif);
                    cout << GREEN << "[OK] Record registrado exitosamente.\n" << RESET;
                    return;
                }
                break;
            }

            default:
                cout << RED << "[!] Comando invalido. Usa 'r', 'b', 'g' o 's'.\n" << RESET;
                break;
        }
    }
}

// 11. Menu principal estilizado
void mostrarMenu() {
    cout << CYAN << BOLD
         << "============================================================================\n"
         << "   ____  __  _______ _________    __  ________   _____   _____     __  __   \n"
         << "  / __ )/ / / / ___// ____/   |  /  |/  /  _/ | / /   | / ___/   _/_/ _/_/  \n"
         << " / __  / / / /\\__ \\/ /   / /| | / /|_/ // //  |/ / /| | \\__ \\   _/_/ _/_/   \n"
         << "/ /_/ / /_/ /___/ / /___/ ___ |/ /  / // // /|  / ___ |___/ /  /_/  /_/     \n"
         << "\\____/\\____//____/\\____/_/  |_/_/  /_/___/_/ |_/_/  |_/____/                \n"
         << "============================================================================\n" << RESET
         << YELLOW << "            [Proyecto Final - Programacion de Computadores UNAL]            \n\n" << RESET
         << CYAN << "+--------------------------------------------------------------------------+\n"
         << "|" << RESET << BOLD << "                              MENU PRINCIPAL                              " << CYAN << "|\n"
         << "+--------------------------------------------------------------------------+\n"
         << "|" << RESET << "  " << GREEN << "[1]" << RESET << "  Nueva Partida - Facil                ( 8x8  | 10 Minas )           " << CYAN << "|\n"
         << "|" << RESET << "  " << YELLOW << "[2]" << RESET << "  Nueva Partida - Medio                (16x16 | 40 Minas )           " << CYAN << "|\n"
         << "|" << RESET << "  " << RED << "[3]" << RESET << "  Nueva Partida - Personalizada        (Filas x Cols x Minas)        " << CYAN << "|\n"
         << "|" << RESET << "  " << BLUE << "[4]" << RESET << "  Cargar Partida Guardada              (partida_guardada.txt)        " << CYAN << "|\n"
         << "|" << RESET << "  " << MAGENTA << "[5]" << RESET << "  Salon de la Fama / Records           (Top 5 Mejores Tiempos)       " << CYAN << "|\n"
         << "|" << RESET << "  " << WHITE << "[6]" << RESET << "  Salir del Juego                                                    " << CYAN << "|\n"
         << "+--------------------------------------------------------------------------+\n" << RESET
         << BOLD << "\n>>> Seleccione una opcion [1-6]: " << RESET;
}

// 12. Funcion principal
int main() {
    srand(time(NULL));
    inicializarAudio();

    int opcion = 0;

    mostrarMenu();
    sonidoMenuInicio();

    do {
        if (opcion != 0) {
            mostrarMenu();
        }

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << RED << "\n[!] Entrada invalida. Ingrese un numero entre 1 y 6.\n" << RESET;
            opcion = -1;
            continue;
        }

        switch (opcion) {
            case 1:
                sonidoSeleccionOpcion();
                jugar(8, 8, 10);
                break;

            case 2:
                sonidoSeleccionOpcion();
                jugar(16, 16, 40);
                break;

            case 3: {
                sonidoSeleccionOpcion();
                int f, c, m;
                cout << "\n   Ingrese numero de filas (5-30): ";
                cin >> f;
                cout << "   Ingrese numero de columnas (5-30): ";
                cin >> c;
                cout << "   Ingrese numero de minas: ";
                cin >> m;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << RED << "\n[!] Los parametros deben ser numeros enteros.\n" << RESET;
                } else if (f >= 5 && f <= 30 && c >= 5 && c <= 30 && m > 0 && m < f * c) {
                    jugar(f, c, m);
                } else {
                    cout << RED << "\n[!] Parametros invalidos. Verifique las dimensiones y minas.\n" << RESET;
                }
                break;
            }

            case 4: {
                sonidoSeleccionOpcion();
                int f, c, m, t;
                vector<vector<int> > minas;
                vector<vector<char> > visible;
                if (cargarPartida("partida_guardada.txt", &f, &c, &m, &t, &minas, &visible)) {
                    cout << GREEN << "\n[OK] Partida cargada con exito. Tiempo acumulado: " << t << " s\n" << RESET;
                    jugar(f, c, m, t, &minas, &visible);
                }
                break;
            }

            case 5:
                sonidoSeleccionOpcion();
                mostrarRecords();
                break;

            case 6:
                sonidoSeleccionOpcion();
                cout << CYAN << "\n   Gracias por jugar Buscaminas++. Exitos en el proyecto.\n\n" << RESET;
                break;

            default:
                cout << RED << "\n[!] Opcion fuera de rango. Seleccione de 1 a 6.\n" << RESET;
                break;
        }
    } while (opcion != 6);

    liberarAudio();
    return 0;
}
