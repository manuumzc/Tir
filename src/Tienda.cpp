// Demo de tienda

#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstdio>  // Para remove()

#include "Arma.h"
#include "GeneradorAleatorioEnteros.h"
#include "Personaje.h"
#include "CodDec.h"

using namespace std;

int main(int argc, char ** argv)
{
    if (argc != 2){
        cerr << "Número de argumentos inválido." << endl;
        cerr << "Uso: " << "[" << argv[0] << "]" << " [Datos personaje]" << endl;
        exit(1);
    }

    int eleccion;
    bool finalizar = false;
    string archivoDatos = argv[1];

    cout << "Cargando personaje con el fichero " << archivoDatos << "." << endl;
    Decodifica(argv[1]);
    Personaje Jugador = CargarDatos(archivoDatos);

    while(!finalizar){
            cout << "Bienvenido a la tienda!" << endl;
            cout << "" << endl;
            cout << "" << endl;
            cout << "" << endl;
            cout << "" << endl;
            cout << "" << endl;
            cout << endl;
            cin >> eleccion;
        
        switch (eleccion)
        {
            case 0:
                break;

            case 1: 
                break;

            case 2: {
                break;
            }
            
            case 3:
                break;

            case 4:
                break;

            default:
                break;
        }
    }

    Codifica(archivoDatos);
    return 0;
}