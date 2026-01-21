/*Demo para gestionar los personajes*/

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
    cout << Jugador.ToString();

    while(!finalizar){
            cout << "¿Qué quieres hacer?" << endl;
            cout << "0. Guardar y salir." << endl;
            cout << "1. Curar al personaje." << endl;
            cout << "2. Cambiar nombre. " << endl;
            cout << "3. Mostrar datos." << endl;
            cout << "4. Subir nivel. " << endl;
            cout << endl;
            cin >> eleccion;
        
        switch (eleccion)
        {
            case 0:
                archivoDatos = "DatosPersonaje[" + Jugador.GetNombre() + "].tir";
                Jugador.GuardarDatos();
                Codifica(archivoDatos);
                finalizar = true;
                break;

            case 1: 
                if (Jugador.GetVida() > Jugador.GetSalud()){
                    RestaurarSalud(Jugador);
                    cout << "Se ha restaurado la salud de " << Jugador.GetNombre() << "." << endl << endl;
                    Jugador.SetRacha(0);
                }
                else
                    cout << Jugador.GetNombre() << " ya tiene el máximo de salud" << endl;
                break;

            case 2: {
                string nuevo;
                cout << "Introduce el nuevo nombre: " << endl;
                cin >> nuevo;
                Jugador.SetNombre(nuevo);
                cout << "Se ha cambiado el nombre a " << nuevo << "." << endl;
                remove(argv[1]);
                break;
            }
            
            case 3:
                cout << Jugador.ToString();
                break;

            case 4:
                Jugador.SubirNivel();
                break;

            default:
                cout << "Opción inválida" << endl;
                break;
        }
    }
    return 0;
}