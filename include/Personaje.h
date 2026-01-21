/*Definición de la clase personaje*/

#ifndef PERSONAJE_H
#define PERSONAJE_H
#include <iostream>
#include <string>
#include <fstream>

#include "Arma.h"
#include "Inventario.h"
#include "GeneradorAleatorioEnteros.h"
#include "Configuracion.h"

#define debug //MIRAR ESTO

using namespace std;

class Personaje {
    private:
        string nombre = "null";
        int nivel = 0;
        int vida;
        int ataque;
        Arma arma;
        Inventario inventario;

        int salud; // Para llevar la cuenta vida.
        int experiencia = 0;
        int racha = 0;

    public:
        // Constructores
        Personaje();
        Personaje(int vida, int ataque, string nombre);
        Personaje(int vida, int ataque);
        Personaje(int vida, int ataque, const Arma & arma);

        // Constructor por fichero
        Personaje (string datos);

        string GetNombre() const;
        int GetVida() const;
        int GetAtaque() const;
        int GetSalud() const;
        int GetNivel() const;
        int GetRacha() const;
        int GetExperiencia() const;

        void SetVida(int);
        void SetAtaque(int);
        void SetNombre(string);
        void SetSalud(int);
        void SetNivel(int);
        void SetRacha(int);
        void SetExperiencia(int);

        bool EstaVivo() const;

        //Acciones disponibles del personaje
    
        // Método que permite que el personaje pueda interactuar con otro, el segundo parámetro
        // sirve para que el segundo funcione de forma automatica (bot)
        void Accion(Personaje & enemigo, bool automatico=false);
    
        void Atacar(Personaje & enemigo, bool automatico=false);
        void Curarse();

        void GuardarDatos();

        void SubirNivel();

        void ObtenerExperiencia();

        string ToString();

        //Funciones que se usaran con los operadores

        void ObtenerArma(const Arma & _arma);

        //Funciones friend auxiliares

        friend Personaje CrearPersonajeAleatorio(bool automatico);

        friend Personaje CargarDatos(string datos);

        friend void MostrarSalud(const Personaje & npc);

        friend void RestaurarSalud(Personaje & npc);

        friend void SumarRacha(Personaje & npc);
};

// Las declaraciones están duplicadas porque hacen falta en otros ámbitos (como el main)

Personaje CrearPersonajeAleatorio(bool automatico=false);
Personaje CargarDatos(string datos);
void RestaurarSalud(Personaje & npc);
void SumarRacha(Personaje & npc);

#endif
