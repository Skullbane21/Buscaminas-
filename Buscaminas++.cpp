#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

// Colores ANSI para consola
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

// Prototipos de funciones
void menu();
void inicializarMinas(int numMinas, int primerFila, int primerCol, vector<vector<int> >& minas);
void imprimirTablero(const vector<vector<char> >& visible, int minasRestantes);
void revelarRecursivo(int f, int c, const vector<vector<int> >& minas, vector<vector<char> >& visible);
bool verificarVictoria(const vector<vector<int> >& minas, const vector<vector<char> >& visible);
void guardarPartida(const string& ruta, int minasTotales, int tiempoTranscurrido,
                    const vector<vector<int> >& minas, const vector<vector<char> >& visible);
bool cargarPartida(const string& ruta, int* filas, int* cols, int* minasTotales, int* tiempoTranscurrido,
                   vector<vector<int> >& minas, vector<vector<char> >& visible);
void ordenarRecords(vector<string>& nombres, vector<int>& tiempos, vector<string>& dificultades);
void guardarRecord(const string& nombre, int segundos, const string& dif);
void mostrarRecords();
void jugar(int filas, int cols, int numMinas, bool partidaCargada, int tiempoInicial,
           vector<vector<int> >& minas, vector<vector<char> >& visible);

// 1. Funcion recursiva: despeje en cascada (Flood Fill)
void revelarRecursivo(int f, int c, const vector<vector<int> >& minas, vector<vector<char> >& visible) {
    int filas = minas.size();
    int cols = minas[0].size();

    // Casos base: fuera de limites, ya revelada/con bandera o mina
    if (f < 0 || f >= filas || c < 0 || c >= cols) return;
    if (visible[f][c] != '.' || minas[f][c] == -1) return;

    // Frontera numerica: revela el numero y detiene la expansion
    if (minas[f][c] > 0) {
        visible[f][c] = minas[f][c] + '0';
        return;
    }

    // Casilla vacia (0 minas vecinas): se marca descubierta y expande a los 8 vecinos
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
void inicializarMinas(int numMinas, int primerFila, int primerCol, vector<vector<int> >& minas) {
    int filas = minas.size();
    int cols = minas[0].size();

    int puestas = 0;
    while (puestas < numMinas) {
        int rFila = rand() % filas;
        int rCol = rand() % cols;
        if ((rFila == primerFila && rCol == primerCol) || minas[rFila][rCol] == -1) {
            continue;
        }
        minas[rFila][rCol] = -1;
        puestas++;
    }

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            if (minas[i][j] == -1) continue;
            int contador = 0;
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < filas && nj >= 0 && nj < cols && minas[ni][nj] == -1) {
                        contador++;
                    }
                }
            }
            minas[i][j] = contador;
        }
    }
}

// 3. Dibuja el tablero en consola con colores ANSI
void imprimirTablero(const vector<vector<char> >& visible, int minasRestantes) {
    int filas = visible.size();
    int cols = visible[0].size();

    cout << "\n   " << AMARILLO << NEGRILLA << "[Minas Restantes / Banderas: "
         << minasRestantes << "]" << REINICIAR << "\n\n     " << CIAN << NEGRILLA;
    for (int j = 0; j < cols; j++) {
        if (j < 10) cout << " " << j << " ";
        else cout << j << " ";
    }
    cout << REINICIAR << "\n    +" << CIAN;
    for (int j = 0; j < cols; j++) cout << "---";
    cout << "+" << REINICIAR << "\n";

    for (int i = 0; i < filas; i++) {
        if (i < 10) cout << CIAN << NEGRILLA << "  " << i << " " << REINICIAR << "|";
        else cout << CIAN << NEGRILLA << " " << i << " " << REINICIAR << "|";

        for (int j = 0; j < cols; j++) {
            switch (visible[i][j]) {
                case '.': cout << BLANCO << " - " << REINICIAR; break;
                case 'B': cout << ROJO << NEGRILLA << " P " << REINICIAR; break;
                case ' ': cout << "   "; break;
                case '*': cout << BG_ROJO << BLANCO << NEGRILLA << " * " << REINICIAR; break;
                case '1': cout << AZUL << NEGRILLA << " 1 " << REINICIAR; break;
                case '2': cout << VERDE << NEGRILLA << " 2 " << REINICIAR; break;
                case '3': cout << ROJO << NEGRILLA << " 3 " << REINICIAR; break;
                case '4': cout << MAGENTA << NEGRILLA << " 4 " << REINICIAR; break;
                default:  cout << AMARILLO << NEGRILLA << " " << visible[i][j] << " " << REINICIAR; break;
            }
        }
        cout << "|\n";
    }

    cout << "    +" << CIAN;
    for (int j = 0; j < cols; j++) cout << "---";
    cout << "+" << REINICIAR << "\n";
}

// 4. Verifica si todas las casillas sin mina ya fueron descubiertas
bool verificarVictoria(const vector<vector<int> >& minas, const vector<vector<char> >& visible) {
    int filas = minas.size();
    int cols = minas[0].size();
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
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
        cout << ROJO << "\n[!] Error: No se pudo crear el archivo de guardado.\n" << REINICIAR;
        return;
    }

    int filas = minas.size();
    int cols = minas[0].size();
    archivo << filas << " " << cols << " " << minasTotales << " " << tiempoTranscurrido << "\n";

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            archivo << minas[i][j];
            if (j < cols - 1) archivo << ",";
        }
        archivo << "\n";
    }

    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            char c = visible[i][j];
            if (c == ' ') c = '_';
            archivo << c;
            if (j < cols - 1) archivo << ",";
        }
        archivo << "\n";
    }

    archivo.close();
    cout << VERDE << NEGRILLA << "\n[OK] Partida guardada con exito en '" << ruta << "'\n" << REINICIAR;
}

// 6. Carga una partida guardada devolviendo los datos mediante punteros y referencias
bool cargarPartida(const string& ruta, int* filas, int* cols, int* minasTotales, int* tiempoTranscurrido,
                   vector<vector<int> >& minas, vector<vector<char> >& visible) {
    ifstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        cout << ROJO << "\n[!] Error: No se encontro el archivo '" << ruta << "'\n" << REINICIAR;
        return false;
    }

    string linea;
    if (!getline(archivo, linea)) return false;
    stringstream ssCabecera(linea);
    if (!(ssCabecera >> *filas >> *cols >> *minasTotales >> *tiempoTranscurrido) || *filas <= 0 || *cols <= 0) {
        return false;
    }

    minas = vector<vector<int> >(*filas, vector<int>(*cols));
    visible = vector<vector<char> >(*filas, vector<char>(*cols));

    for (int i = 0; i < *filas; i++) {
        if (!getline(archivo, linea)) return false;
        stringstream ss(linea);
        string celda;
        for (int j = 0; j < *cols; j++) {
            getline(ss, celda, ',');
            minas[i][j] = atoi(celda.c_str());
        }
    }

    for (int i = 0; i < *filas; i++) {
        if (!getline(archivo, linea)) return false;
        stringstream ss(linea);
        string celda;
        for (int j = 0; j < *cols; j++) {
            getline(ss, celda, ',');
            char c = '.';
            if (!celda.empty()) c = celda[0];
            if (c == '_') c = ' ';
            visible[i][j] = c;
        }
    }

    archivo.close();
    return true;
}

// 7. Ordena los tres vectores paralelos de records por tiempo ascendente (Bubble Sort)
void ordenarRecords(vector<string>& nombres, vector<int>& tiempos, vector<string>& dificultades) {
    int n = tiempos.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tiempos[j] > tiempos[j + 1]) {
                int tempTiempo = tiempos[j];
                tiempos[j] = tiempos[j + 1];
                tiempos[j + 1] = tempTiempo;

                string tempNombre = nombres[j];
                nombres[j] = nombres[j + 1];
                nombres[j + 1] = tempNombre;

                string tempDif = dificultades[j];
                dificultades[j] = dificultades[j + 1];
                dificultades[j + 1] = tempDif;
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

// 9. Lee, ordena y muestra el Top 5 de records usando vectores paralelos
void mostrarRecords() {
    ifstream entrada("records.txt");
    if (!entrada.is_open()) {
        cout << AMARILLO << "\n[i] Aun no hay records registrados en 'records.txt'.\n" << REINICIAR;
        return;
    }

    vector<string> nombres;
    vector<int> tiempos;
    vector<string> dificultades;
    string linea;

    while (getline(entrada, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string nom, segStr, dif;
        getline(ss, nom, ',');
        getline(ss, segStr, ',');
        getline(ss, dif);

        if (!nom.empty() && !segStr.empty()) {
            nombres.push_back(nom);
            tiempos.push_back(atoi(segStr.c_str()));
            dificultades.push_back(dif);
        }
    }
    entrada.close();

    if (tiempos.empty()) {
        cout << AMARILLO << "\n[i] El archivo de records no contiene datos validos.\n" << REINICIAR;
        return;
    }

    ordenarRecords(nombres, tiempos, dificultades);

    cout << CIAN << NEGRILLA
         << "\n   +============================================================+\n"
         << "   |             SALON DE LA FAMA (MEJORES TIEMPOS)             |\n"
         << "   +============================================================+\n" << REINICIAR
         << "    " << NEGRILLA << "Pos\tJugador\t\tTiempo (s)\tDificultad" << REINICIAR << "\n"
         << "   --------------------------------------------------------------\n";

    int tope = tiempos.size();
    if (tope > 5) tope = 5;

    for (int i = 0; i < tope; i++) {
        string medalla = "";
        if (i == 0) medalla = "[ORO]";
        else if (i == 1) medalla = "[PLATA]";
        else if (i == 2) medalla = "[BRONCE]";

        cout << "    " << i + 1 << ".\t" << nombres[i] << "\t\t"
             << tiempos[i] << " s\t\t" << dificultades[i] << " "
             << AMARILLO << medalla << REINICIAR << "\n";
    }
    cout << "   +============================================================+\n\n";
}

// 10. Motor principal de una partida
void jugar(int filas, int cols, int numMinas, bool partidaCargada, int tiempoInicial,
           vector<vector<int> >& minas, vector<vector<char> >& visible) {
    bool primerMovimiento = !partidaCargada;
    if (primerMovimiento) {
        minas = vector<vector<int> >(filas, vector<int>(cols, 0));
        visible = vector<vector<char> >(filas, vector<char>(cols, '.'));
    }

    time_t inicio = time(NULL);

    while (true) {
        int banderasPuestas = 0;
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                if (visible[i][j] == 'B') banderasPuestas++;
            }
        }

        imprimirTablero(visible, numMinas - banderasPuestas);

        cout << NEGRILLA << "\n   +------------------ ACCIONES DE JUEGO -------------------+\n" << REINICIAR
             << "   | " << VERDE << "r <f> <c>" << REINICIAR << " -> Revelar casilla (Ejemplo: r 2 3)             |\n"
             << "   | " << ROJO << "b <f> <c>" << REINICIAR << " -> Poner/Quitar Bandera 'P' (Ejemplo: b 2 3)      |\n"
             << "   | " << CIAN << "g" << REINICIAR << "         -> Guardar y volver al menu                    |\n"
             << "   | " << AMARILLO << "s" << REINICIAR << "         -> Salir al menu principal                     |\n"
             << "   +--------------------------------------------------------+\n"
             << NEGRILLA << "   >>> Ingrese comando: " << REINICIAR;

        char accion;
        if (!(cin >> accion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        accion = tolower(accion);

        switch (accion) {
            case 's':
                cout << AMARILLO << "\nRegresando al menu principal...\n" << REINICIAR;
                return;

            case 'g':
                if (primerMovimiento) {
                    cout << AMARILLO << "[!] Debes revelar al menos una casilla antes de guardar.\n" << REINICIAR;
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
                    cout << ROJO << "[!] Coordenadas invalidas. Deben ser numeros.\n" << REINICIAR;
                    break;
                }

                if (f < 0 || f >= filas || c < 0 || c >= cols) {
                    cout << ROJO << "[!] Coordenadas fuera de rango [0 a " << filas - 1
                         << "][0 a " << cols - 1 << "].\n" << REINICIAR;
                    break;
                }

                if (accion == 'b') {
                    if (visible[f][c] == '.') visible[f][c] = 'B';
                    else if (visible[f][c] == 'B') visible[f][c] = '.';
                    else cout << AMARILLO << "[!] No puedes poner bandera en una casilla ya revelada.\n" << REINICIAR;
                    break;
                }

                if (visible[f][c] == 'B') {
                    cout << AMARILLO << "[!] La casilla tiene una bandera. Retirala con 'b "
                         << f << " " << c << "'.\n" << REINICIAR;
                    break;
                }

                if (primerMovimiento) {
                    inicializarMinas(numMinas, f, c, minas);
                    primerMovimiento = false;
                }

                if (minas[f][c] == -1) {
                    for (int i = 0; i < filas; i++) {
                        for (int j = 0; j < cols; j++) {
                            if (minas[i][j] == -1) visible[i][j] = '*';
                        }
                    }
                    imprimirTablero(visible, 0);
                    cout << BG_ROJO << BLANCO << NEGRILLA << "\n   ========================================================   " << REINICIAR << "\n"
                         << BG_ROJO << BLANCO << NEGRILLA << "       [X] BOOOOOM! HAS PISADO UNA MINA. FIN DE PARTIDA.      " << REINICIAR << "\n"
                         << BG_ROJO << BLANCO << NEGRILLA << "   ========================================================   \n" << REINICIAR;
                    return;
                }

                revelarRecursivo(f, c, minas, visible);

                if (verificarVictoria(minas, visible)) {
                    int tiempoTotal = tiempoInicial + (int)(time(NULL) - inicio);
                    imprimirTablero(visible, 0);
                    cout << BG_VERDE << BLANCO << NEGRILLA << "\n   ========================================================   " << REINICIAR << "\n"
                         << BG_VERDE << BLANCO << NEGRILLA << "       [VICTORIA] FELICIDADES! HAS DESPEJADO EL TABLERO.      " << REINICIAR << "\n"
                         << BG_VERDE << BLANCO << NEGRILLA << "   ========================================================   \n" << REINICIAR
                         << VERDE << NEGRILLA << "   Tiempo Total Registrado: " << tiempoTotal << " segundos.\n\n" << REINICIAR
                         << NEGRILLA << "   >>> Ingrese su nombre para el salon de la fama: " << REINICIAR;

                    string nombreJugador;
                    cin >> nombreJugador;
                    string dif = "Personalizado";
                    if (filas == 8 && cols == 8 && numMinas == 10) dif = "Facil";
                    else if (filas == 16 && cols == 16 && numMinas == 40) dif = "Medio";

                    guardarRecord(nombreJugador, tiempoTotal, dif);
                    cout << VERDE << "[OK] Record registrado exitosamente.\n" << REINICIAR;
                    return;
                }
                break;
            }

            default:
                cout << ROJO << "[!] Comando invalido. Usa 'r', 'b', 'g' o 's'.\n" << REINICIAR;
                break;
        }
    }
}

// 11. Menu principal estilizado
void menu() {
    cout << CIAN << NEGRILLA
         << "   =============================================================================\n"
         << "       ____  _   _ ____   ____    _    __  __ ___ _   _    _    ____   \n"
         << "      | __ )| | | / ___| / ___|  / \\  |  \\/  |_ _| \\ | |  / \\  / ___|  \n"
         << "      |  _ \\| | | \\___ \\| |     / _ \\ | |\\/| || ||  \\| | / _ \\ \\___ \\  \n"
         << "      | |_) | |_| |___) | |___ / ___ \\| |  | || || |\\  |/ ___ \\ ___) | \n"
         << "      |____/ \\___/|____/ \\____/_/   \\_\\_|  |_|___|_| \\_/_/   \\_\\____/  ++\n"
         << "   =============================================================================\n" << REINICIAR
         << AMARILLO << NEGRILLA << "             [Proyecto Final - Programacion de Computadores UNAL]               \n\n" << REINICIAR
         << CIAN << "   +---------------------------------------------------------------------------+\n" << REINICIAR
         << CIAN << "   |" << BLANCO << NEGRILLA << "                              MENU PRINCIPAL                               " << CIAN << "|\n" << REINICIAR
         << CIAN << "   +---------------------------------------------------------------------------+\n" << REINICIAR
         << CIAN << "   |  " << VERDE    << NEGRILLA << "[1]" << REINICIAR << "  Nueva Partida - Facil          " << BLANCO << "( 8x8   |  10 Minas )" << CIAN << "                |\n"
         << CIAN << "   |  " << AMARILLO << NEGRILLA << "[2]" << REINICIAR << "  Nueva Partida - Medio          " << BLANCO << "( 16x16 |  40 Minas )" << CIAN << "                |\n"
         << CIAN << "   |  " << ROJO     << NEGRILLA << "[3]" << REINICIAR << "  Nueva Partida - Personalizada  " << BLANCO << "( Filas x Cols x Minas )" << CIAN << "             |\n"
         << CIAN << "   |  " << AZUL     << NEGRILLA << "[4]" << REINICIAR << "  Cargar Partida Guardada        " << BLANCO << "( partida_guardada.txt )" << CIAN << "             |\n"
         << CIAN << "   |  " << MAGENTA  << NEGRILLA << "[5]" << REINICIAR << "  Salon de la Fama / Records     " << BLANCO << "( Top 5 Mejores Tiempos )" << CIAN << "            |\n"
         << CIAN << "   |  " << BLANCO   << NEGRILLA << "[6]" << REINICIAR << "  Salir del Juego                                                     " << CIAN << "|\n"
         << CIAN << "   +---------------------------------------------------------------------------+\n" << REINICIAR
         << NEGRILLA << "\n   >>> Seleccione una opcion [1-6]: " << REINICIAR;
}

// 12. Funcion principal
int main() {
    srand(time(NULL));
    int opcion = 0;
    vector<vector<int> > minas;
    vector<vector<char> > visible;

    do {
        menu();
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << ROJO << "\n[!] Entrada invalida. Ingrese un numero entre 1 y 6.\n" << REINICIAR;
            continue;
        }

        switch (opcion) {
            case 1:
                jugar(8, 8, 10, false, 0, minas, visible);
                break;

            case 2:
                jugar(16, 16, 40, false, 0, minas, visible);
                break;

            case 3: {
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
                    cout << ROJO << "\n[!] Los parametros deben ser numeros enteros.\n" << REINICIAR;
                } else if (f >= 5 && f <= 30 && c >= 5 && c <= 30 && m > 0 && m < f * c) {
                    jugar(f, c, m, false, 0, minas, visible);
                } else {
                    cout << ROJO << "\n[!] Parametros invalidos. Verifique las dimensiones y minas.\n" << REINICIAR;
                }
                break;
            }

            case 4: {
                int f, c, m, t;
                if (cargarPartida("partida_guardada.txt", &f, &c, &m, &t, minas, visible)) {
                    cout << VERDE << "\n[OK] Partida cargada con exito. Tiempo acumulado: " << t << " s\n" << REINICIAR;
                    jugar(f, c, m, true, t, minas, visible);
                }
                break;
            }

            case 5:
                mostrarRecords();
                break;

            case 6:
                cout << CIAN << "\n   Gracias por jugar Buscaminas++. Exitos en el proyecto.\n\n" << REINICIAR;
                break;

            default:
                cout << ROJO << "\n[!] Opcion fuera de rango. Seleccione de 1 a 6.\n" << REINICIAR;
                break;
        }
    } while (opcion != 6);

    return 0;
}
