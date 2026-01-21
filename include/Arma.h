/*Definición de la clase Arma*/

#ifndef Arma_H
#define Arma_H

#include <iostream>
#include <string>

#include "GeneradorAleatorioEnteros.h"
#include "Configuracion.h"

using namespace std;


enum class Calidad {comun, rara, epico, legendario};

class Arma {
    private:
        string nombre = "null";
        int danio;
        Calidad calidad;
    public:
        Arma();
        Arma(int danio, Calidad calidad);
        Arma(string nombre, int danio, Calidad calidad);

        int GetDanio() const;
        Calidad GetCalidad() const;
        string GetNombre() const;
        
        //FUNCIONES FRIEND AUXILIARES

        friend Arma GenerarArmaAleatoria();
        friend string CalidadToString(Calidad c);
};

Arma GenerarArmaAleatoria();
string CalidadToString(Calidad c);

#endif
