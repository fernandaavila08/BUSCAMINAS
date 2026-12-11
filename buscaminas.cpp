#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;


int filas, columnas, minas;
int banderas = 0;
int descubiertas = 0;

bool terminado = false;
bool primerClick = true;

int matriz_minas[16][30];
char tablero[16][30];



void menu() {

    int opcion;

    cout << "\n BUSCAMINAS\n";
    cout << "1. NOOB\n";
    cout << "2. PRO\n";
    cout << "3. HACKER\n";
    cout << "Selecciona un nivel: ";
    cin >> opcion;

    switch (opcion) {

        case 1:
            filas = 9;
            columnas = 9;
            minas = 10;
            break;

        case 2:
            filas = 16;
            columnas = 16;
            minas = 40;
            break;

        case 3:
            filas = 16;
            columnas = 30;
            minas = 99;
            break;

        default:
            cout << "Opcion incorrecta.\n JUGARAS NOOB POR SER NOOB Y NO PONER UNA OPCION VALIDA.\n";
            filas = 9;
            columnas = 9;
            minas = 10;
    }
}



void inicio() {

    for (int i = 0; i < filas; i++) {

        for (int j = 0; j < columnas; j++) {

            matriz_minas[i][j] = 0;
            tablero[i][j] = '#';
        }
    }

    banderas = 0;
    descubiertas = 0;
    terminado = false;
    primerClick = true;
}


void poner_mina() {

    int minas_colocodas = 0;

    while (minas_colocodas < minas) {

        int x = rand() % filas;
        int y = rand() % columnas;

        if (matriz_minas[x][y] != -1) {

            matriz_minas[x][y] = -1;
            minas_colocodas++;
        }
    }
}


void minas_alrededor() {

    for (int i = 0; i < filas; i++) {

        for (int j = 0; j < columnas; j++) {

            if (matriz_minas[i][j] == -1) {
                continue;
            }

            int conta = 0;

            for (int k = -1; k <= 1; k++) {

                for (int l = -1; l <= 1; l++) {

                    int sum1 = i + k;
                    int sum2 = j + l;

                    if (sum1 >= 0 && sum1 < filas &&
                        sum2 >= 0 && sum2 < columnas) {

                        if (matriz_minas[sum1][sum2] == -1) {
                            conta++;
                        }
                    }
                }
            }

            matriz_minas[i][j] = conta;
        }
    }
}



void mostrar_tablero() {

    cout << "\n   ";

    for (int i = 0; i < columnas; i++) {
        cout << setw(3) << i + 1;
    }

    cout << "\n";

    for (int i = 0; i < filas; i++) {

        cout << setw(2) << i + 1 << " ";

        for (int j = 0; j < columnas; j++) {

            cout << setw(3) << tablero[i][j];
        }

        cout << "\n";
    }

    cout << "\nBanderas: " << banderas;
    cout << " / " << minas << "\n";

    cout << "Casillas descubiertas: " << descubiertas;
    cout << " / " << filas * columnas - minas << "\n";
}



void primerClickSeguro(int x, int y) {

    if (matriz_minas[x][y] == -1) {

        matriz_minas[x][y] = 0;

        int sum1, sum2;

        do {

            sum1 = rand() % filas;
            sum2 = rand() % columnas;

        } while (matriz_minas[sum1][sum2] == -1 ||
                 (sum1 == x && sum2 == y));

        matriz_minas[sum1][sum2] = -1;

        minas_alrededor();
    }

    primerClick = false;
}



void revelar_casilla(int x, int y) {

    if (x < 0 || x >= filas ||
        y < 0 || y >= columnas) {
        return;
    }

    if (tablero[x][y] != '#') {
        return;
    }

    if (matriz_minas[x][y] == -1) {
        return;
    }

    tablero[x][y] = '0' + matriz_minas[x][y];

    descubiertas++;

    if (matriz_minas[x][y] == 0) {

        for (int i = -1; i <= 1; i++) {

            for (int j = -1; j <= 1; j++) {

                if (i != 0 || j != 0) {

                    revelar_casilla(x + i, y + j);
                }
            }
        }
    }
}


void poner_bandera(int x, int y) {

    if (tablero[x][y] == '#') {

        tablero[x][y] = 'F';
        banderas++;

        cout << "Bandera colocada.\n";
    }

    else if (tablero[x][y] == 'F') {

        tablero[x][y] = '#';
        banderas--;

        cout << "Bandera retirada.\n";
    }

    else {

        cout << "No puedes colocar una bandera aqui.\n";
    }
}


void ganar() {

    int casillas_seguras = filas * columnas - minas;

    if (descubiertas == casillas_seguras) {

        terminado = true;

        cout << "\n¡FELICIDADES! GANASTE EL BUSCAMINAS.\n";
    }
}



void perder() {

    terminado = true;

    cout << "\n¡BOOM! ENCONTRASTE UNA MINA.\n";
    cout << "HAS PERDIDO.\n";

    for (int i = 0; i < filas; i++) {

        for (int j = 0; j < columnas; j++) {

            if (matriz_minas[i][j] == -1) {

                tablero[i][j] = '*';
            }
        }
    }

    mostrar_tablero();
}


void jugar() {

    int opcion;
    int x, y;

    inicio();

    poner_mina();
    minas_alrededor();

    while (!terminado) {

        mostrar_tablero();

        cout << "\n TU TURNO\n";
        cout << "1. Descubrir casilla\n";
        cout << "2. Colocar o quitar bandera\n";
        cout << "0. Salir de la partida\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        if (opcion == 0) {
            terminado = true;
            cout << "¡¿PORQUE HACES RAGEQUIT JAJAJAKSJASKASJKASKJAJSKJKASJKSAJASJSAASKJASJSAJKASJKASJKAS?!.\n";
        }

        else if (opcion == 1 || opcion == 2) {
            cout << "Ingresa la fila: ";
            cin >> x;
            cout << "Ingresa la columna: ";
            cin >> y;
            x--;
            y--;

            if (x < 0 || x >= filas ||
                y < 0 || y >= columnas) {
                cout << "Coordenadas incorrectas.\n";
            }

            else if (opcion == 1) {
                if (tablero[x][y] == 'F') {
                    cout << "Primero retira la bandera.\n";
                }

                else if (tablero[x][y] == '#') {

                    if (primerClick) {
                        primerClickSeguro(x, y);
                    }

                    if (matriz_minas[x][y] == -1) {
                        perder();
                    }

                    else {
                        revelar_casilla(x, y);
                        ganar();
                    }
                }

                else {
                    cout << "Esta casilla ya esta descubierta.\n";
                }
            }

            else if (opcion == 2) {
                poner_bandera(x, y);
            }
        }

        else {
            cout << "Opcion incorrecta\n";
        }
    }
}


int main() {

    srand(time(0));

    int repetir = 1;

    while (repetir == 1) {

        menu();

        jugar();

        cout << "\n FIN!\n";
        cout << "1. Jugar otra vez\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> repetir;
    }

    cout << "\nGracias por jugar  :P\n";

    return 0;
}
