/*Demo del juego*/

#include <iostream>
#include <iomanip>
#include <cctype>
#include <csignal> // Para saber cuando se ha usado ctrl + c
#include <cstring> // Para strcmp
#include <cstdio>  // Para remove()

#include "Arma.h"
#include "GeneradorAleatorioEnteros.h"
#include "Personaje.h"
#include "CodDec.h"

using namespace std;

string archivo_a_borrar = "";

void manejadorCtrlC(int señal);

int main(int argc, char ** argv)
{
    signal(SIGINT, manejadorCtrlC); // Redirige la señal de ctrl + c

    if (argc == 2)
        archivo_a_borrar = argv[1];

    // Uso de las opciones del juego

    if (argc == 2 && strcmp(argv[1], "Uso") == 0){
        cout << "Opciones del juego: " << endl;
        cout << "[" << argv[0] << "]" << "[Datos personaje]" << endl;
        cout << "Si no se proporcionan datos de personaje se crea aleatorio." << endl;
        exit(0);
    }

    Personaje Personaje1, Enemigo;
    Arma Arma1, Arma2;
    bool automatico;
    char eleccion;

    switch (argc){
        case 1: // No hay fichero de datos
            // Crear personajes
            
            Personaje1 = CrearPersonajeAleatorio();

            cout << "¿Van a jugar dos jugadores? S/N" << endl;
            do{
                cin >> eleccion;
                eleccion = toupper(eleccion);
            }while(eleccion != 'S' && eleccion != 'N');
            
            if (eleccion == 'N'){
                Enemigo = CrearPersonajeAleatorio(true);
                automatico = true;
            }
            else
                Enemigo = CrearPersonajeAleatorio();
            
            // Crear armas 
            
            Arma1 = GenerarArmaAleatoria();
            Arma2 = GenerarArmaAleatoria();
            
            // Asignar armas a los personajes
            
            Personaje1.ObtenerArma(Arma1);
            Enemigo.ObtenerArma(Arma2);
            break;

        case 2: //Se introduce un fichero de datos de personaje
            cout << "Cargando personaje con el fichero " << argv[1] << "." << endl;
            Decodifica(argv[1]);
            Personaje1 = CargarDatos(argv[1]);

            cout << "Datos del personaje cargado" << endl;
            cout << Personaje1.ToString();

            Enemigo = CrearPersonajeAleatorio(true);
            automatico = true;
            break;

        default:
            cerr << "Número de argumentos inválido." << endl;
            exit(1);
    }

    // Simular pelea
    bool volver_jugar = true;

    while(volver_jugar){

        cout << "¡Comienza la pelea!" << endl;
        
        while (Personaje1.EstaVivo() && Enemigo.EstaVivo()) {
            cout << Personaje1.GetNombre() << " ataca a " << Enemigo.GetNombre() << endl;
            Personaje1.Accion(Enemigo);
            if (Enemigo.EstaVivo()) {
                cout << Enemigo.GetNombre() << " ataca a " << Personaje1.GetNombre() << endl;
                Enemigo.Accion(Personaje1, automatico);
            }
        }
        
        if (Personaje1.GetSalud() != 0){
            cout << "Ha ganado " << Personaje1.GetNombre() << "!!!" << endl;
            MostrarSalud(Personaje1);
            SumarRacha(Personaje1);
            Personaje1.ObtenerExperiencia();
        }
        else{
            cout << "Ha ganado " << Enemigo.GetNombre() << "!!!" << endl;
            cout << Personaje1.GetNombre() << " ha muerto." << endl;
            cout << setw(5) << "FIN DE LA PARTIDA" << endl;
            if (argc == 2)
                remove(argv[1]);
            exit(0);
        }
        
                
        // Volver a jugar 
        
        cout << "¿Quieres volver a jugar? S/N." << endl;
        do{
            cin >> eleccion;
            eleccion = toupper(eleccion);
        }while(eleccion != 'S' && eleccion != 'N');
        
        if (eleccion == 'S')
        Enemigo = CrearPersonajeAleatorio(true);
        else
            volver_jugar = false;

        // Guardar los datos del personaje. (Si no se va a volver a jugar)

        if (!volver_jugar){
            cout << "¿Quieres guardar los datos de " << Personaje1.GetNombre() << "? S/N." << endl;
            do{
                cin >> eleccion;
                eleccion = toupper(eleccion);
            }while(eleccion != 'S' && eleccion != 'N');
            
            if (eleccion == 'S') {
                Personaje1.GuardarDatos();
                string archivo = "DatosPersonaje[" + Personaje1.GetNombre() + "].txt";
                Codifica(archivo);
            }
        }
    }
    
    return 0;
}

void manejadorCtrlC(int señal) {
    cout << "\n[INTERRUPCIÓN] Se ha presionado Ctrl + C." << endl;
    if (!archivo_a_borrar.empty()) {
        if (remove(archivo_a_borrar.c_str()) == 0) {
            cout << "Su personaje ha caido al vacío." << endl;
            cout << "FIN DE LA PARTIDA." << endl;
        } else {
            cerr << "De alguna forma su personaje se ha salvado";
        }
    }
    exit(1); // Salir del programa
}
