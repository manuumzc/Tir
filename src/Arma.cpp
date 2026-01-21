/*Declaración de la clase Arma*/

#include "Arma.h"

#define debug //MIRAR ESTO

Arma::Arma()
    : nombre("null"), danio(0), calidad(Calidad::comun) {
    // Constructor vacío sin generar un arma aleatoria
}

Arma :: Arma(int _danio, Calidad _calidad)
: danio(_danio), calidad(_calidad){}

Arma :: Arma(string _nombre, int _danio, Calidad _calidad)
: nombre(_nombre), danio(_danio), calidad(_calidad){}


int Arma :: GetDanio() const
{
    return danio;
}

Calidad Arma :: GetCalidad() const
{
    return calidad;
}

string Arma :: GetNombre() const
{
    return nombre;
}

//FUNCIONES FRIEND AUXILIARES

Arma GenerarArmaAleatoria()
{   
    GeneradorAleatorioEnteros calidad_aleat (0,3);

    int calidad_int = calidad_aleat.Siguiente();

    GeneradorAleatorioEnteros danio;

    switch (calidad_int) {
        case 0: 
            danio = GeneradorAleatorioEnteros(20,50);
            break;
        case 1: 
            danio = GeneradorAleatorioEnteros(50,100);
            break;
        case 2: 
            danio = GeneradorAleatorioEnteros(100,200);
            break;
        case 3: 
            danio = GeneradorAleatorioEnteros(200,500);
            break;
        default:
            danio = GeneradorAleatorioEnteros(0,0);
            break;
    }

    Calidad calidad = static_cast<Calidad>(calidad_int);
    int danio_int = danio.Siguiente();

    cout << "Estadísticas del arma: " << endl;
    cout << "Daño: " << danio_int << endl;
    cout << "Calidad: " << CalidadToString(calidad) << endl << endl;

    return Arma(danio_int, calidad);

}

string CalidadToString(Calidad c) {
    string calidad;
    switch (c) {
        case Calidad::comun:
            calidad = "Común";
            break;
        case Calidad::rara:
            calidad = "Rara";
            break;
        case Calidad::epico:
            calidad = "Épico";
            break;
        case Calidad::legendario:
            calidad = "Legendario";
            break;
        default:
            calidad = "Desconocido";
            break;
    }
    return calidad;
}