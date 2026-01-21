/*Declaración de la clase Arma*/

#include <iostream>

#include "Personaje.h"
#include "Inventario.h"
#include "Arma.h"
#include "GeneradorAleatorioEnteros.h"

using namespace std;

//Constructor vacío
Personaje :: Personaje() {}

//Constructor completo
Personaje :: Personaje(int _vida, int _ataque, string _nombre)
: vida(_vida), ataque(_ataque), nombre(_nombre), salud(_vida) {}

Personaje :: Personaje(int _vida, int _ataque)
: vida(_vida), ataque(_ataque), salud(_vida) {}

Personaje :: Personaje(int _vida, int _ataque, const Arma & _arma)
: vida(_vida), ataque(_ataque), arma(_arma), salud(_vida) 
{
    ObtenerArma(_arma);
}

Personaje :: Personaje(string datos)
{
    ifstream fi(datos);

    if (!fi){
        cerr << "No se pudo abrir el fichero de carga del personaje." << endl;
        exit(1);
    }

    string cabecera;

    getline(fi, cabecera); // Salto la leyenda.

    if (cabecera != "PERSONAJE"){
        cerr << "El fichero de datos del personaje no es válido." << endl;
        exit(1);
    }

    getline(fi, cabecera);

    // Asigno los valores del fichero al personaje.
    fi >> nombre >> nivel >> vida >> salud >> ataque >> experiencia >> racha;
}

string Personaje :: GetNombre() const
{
    return nombre;
}

int Personaje :: GetVida() const
{
    return vida;
}

int Personaje :: GetAtaque() const
{
    return ataque;
}

int Personaje :: GetSalud() const
{
    return salud;
}

int Personaje :: GetNivel() const
{
    return nivel;
}

int Personaje :: GetRacha() const
{
    return racha;
}

int Personaje :: GetExperiencia() const
{
    return experiencia;
}

void Personaje :: SetVida(int _vida)
{
    vida = _vida;
}

void Personaje :: SetAtaque(int _ataque)
{
    ataque = _ataque;
}

void Personaje :: SetNombre(string _nombre)
{
    nombre = _nombre;
}

void Personaje :: SetSalud(int _salud)
{
    salud = _salud;
}

void Personaje :: SetNivel(int _nivel)
{
    nivel = _nivel;
}

void Personaje :: SetRacha(int _racha)
{
    racha = _racha;
}

void Personaje :: SetExperiencia(int _experiencia)
{
    experiencia = _experiencia;
}

bool Personaje :: EstaVivo() const
{
    return salud > 0;
}

//Acciones disponibles del personaje
void Personaje :: Accion(Personaje & enemigo, bool automatico)
{
    bool finalizar = false;
    int eleccion;
    while (!finalizar)
    {
        if (!automatico)
        {
            cout << "1. Atacar\t\t2. Curarse" << endl << "3. Inventario\t\t4. Huir" << endl;
            cin >> eleccion;
            cout << endl;
        }
        else
        {
            // Se supone que voy a crear una IA que pelee y se cure cuando deba
            GeneradorAleatorioEnteros aleat(0,1);
            
            if (salud < vida * 0.2 && aleat.Siguiente() == 1) // Para darle probabilidad
                eleccion = 2;
            else
                eleccion = 1;
        }
        switch (eleccion)
        {
            case 1:
                Atacar(enemigo, automatico);
                finalizar = true;
                break;
            case 2:
                Curarse();
                finalizar = true;
                break;
            case 3:
                break;
            case 4:
                break;
            default:
                cout << "Opción inválida." << endl;
                if (cin.fail()){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta toda la línea
                    cout << "No has introducido un número." << endl << endl;
                    continue; // Vuelve al inicio del bucle
                }
                break;
        }
    }
    
}

void Personaje :: Atacar(Personaje & enemigo, bool automatico)
{   
    int num;
    GeneradorAleatorioEnteros aleat(1,10);

    if (!automatico){
        do{
            cout << "Elige un número de la suerte [1-10]: ";
            cin >> num;

            if (cin.fail()){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta toda la línea
                cout << "No has introducido un número." << endl << endl;
                continue; // Vuelve al inicio del bucle
            }
            else
                if (1 > num || num > 10)
                    cout << "Has introducido un número fuera de rango." << endl << endl;

        }while (1 > num || num > 10);
    }
    else
        num = aleat.Siguiente();
        
    if (aleat.Siguiente() == num){
        enemigo.salud -= ataque + ataque * 0.8;
        if (!automatico)
            cout << "CRÍTICO" << endl;
    }
    else
        enemigo.salud -= ataque;

    //If para que no salgan valores negativos, queda feo.
    if (enemigo.salud <= 0)
        enemigo.salud = 0;

    MostrarSalud(enemigo);

}

void Personaje :: Curarse()
{
    int pociones = inventario.GetNumPociones();
    if (pociones > 0)
    {   if (vida <= salud + vida * 0.25)
            salud = vida;
        else
            salud += vida * 0.25;
        cout << nombre << " se ha curado y tiene: " << salud << " PS." << endl << endl;
        inventario.SetNumPociones(pociones-1);
        cout << nombre << " tiene " << pociones-1 << " pociones restantes." << endl;
    }
    else
    {
        cout << nombre << " no tiene más pociones en su inventario." << endl;
    }

}

void Personaje :: GuardarDatos()
{
    string cabecera;

    cabecera = "DatosPersonaje[" + nombre + "].tir";

    ofstream fo(cabecera);

    if (!fo){
        cerr << "No se ha podido crear el archivo de salida para guardar los datos" << endl;
        exit(1);
    }

    // Necesario para que se tomo como válido
    fo << "PERSONAJE" << endl;
    fo << "NOMBRE NIVEL VIDA SALUD ATAQUE EXP RACHA" << endl;
    fo << nombre << " " << nivel << " " << vida << " " << salud << " " << ataque;
    fo << " " << experiencia << " " << racha << endl;
}

void Personaje :: SubirNivel()
{
    bool finalizar = false;
    int eleccion;

    if (experiencia >= 100) {
        nivel++;
        cout << nombre << " ha subido a nivel " << nivel << "." << endl;
        experiencia -= 100;

        cout << "¿Qué atributo quieres subir?" << endl;
        while(!finalizar){
            cout << "0. Vida." << endl;
            cout << "1. Ataque." << endl;
            cout << endl;
            cin >> eleccion;

            switch (eleccion)
            {
                case 0:
                    vida += 50;
                    finalizar = true;
                    break;
                case 1:
                    ataque += 20;
                    finalizar = true;
                    break;
                default:
                    cout << "Opción no válida." << endl;
            }
        }
    }
    else {
        cout << "No se ha podido subir de nivel." << endl;
        cout << nombre << " tiene " << experiencia << " puntos de experiencia." << endl;
    }
}
void Personaje :: ObtenerExperiencia()
{
    GeneradorAleatorioEnteros exp(1,30);
    int exp_int = exp.Siguiente();
    exp_int += racha * 0.1 * exp_int;
    experiencia += exp_int;
    cout << nombre << " obtuvo " << exp_int << " puntos de experiencia."
         <<" Con un multiplicador de " << racha * 0.1 << "." << endl;
}

string Personaje :: ToString()
{   
    string datos;

    datos = "Estadísticas de " + nombre + ":\n";
    datos += "Nivel: " + to_string(nivel) + "\n";
    datos += "Vida: " + to_string(vida) + "\n";
    datos += "Salud actual: " + to_string(salud) + "\n";
    datos += "Ataque: " + to_string(ataque) + "\n";
    datos += "Experiencia: " + to_string(experiencia) + "\n";
    datos += "Racha: " + to_string(racha) + "\n\n";
    
    return datos;
}

//Funciones que se usaran con los operadores

void Personaje :: ObtenerArma(const Arma & _arma)
{
    arma = _arma;

    ataque += _arma.GetDanio();

    cout << nombre << " ha obtenido el arma " << _arma.GetNombre() 
         << " y su ataque es de: " << ataque << endl;
}

//Funciones friend auxiliares

Personaje CrearPersonajeAleatorio(bool automatico)
{   
    GeneradorAleatorioEnteros calidad_aleat (0,3);

    int calidad_int = calidad_aleat.Siguiente();

    GeneradorAleatorioEnteros ataque;
    GeneradorAleatorioEnteros salud;

    switch (calidad_int) {
        case 0: 
            ataque = GeneradorAleatorioEnteros(10,50);
            salud = GeneradorAleatorioEnteros(1000,2000);
            break;
        case 1: 
            ataque = GeneradorAleatorioEnteros(50,100);
            salud = GeneradorAleatorioEnteros(2000,3000);
            break;
        case 2: 
            ataque = GeneradorAleatorioEnteros(100,200);
            salud = GeneradorAleatorioEnteros(3000,4000);
            break;
        case 3: 
            ataque = GeneradorAleatorioEnteros(200,500);
            salud = GeneradorAleatorioEnteros(4000,6000);
            break;
        default:
            ataque = GeneradorAleatorioEnteros(0,0);
            salud = GeneradorAleatorioEnteros(0,0);
            break;
    }

    int ataque_int = ataque.Siguiente();
    int salud_int = salud.Siguiente();

    string nombre = "Enemigo";

    if (!automatico){
        cout << "Introduce el nombre del personaje: ";
        cin >> nombre;
    }
    
    Personaje resultado(salud_int, ataque_int, nombre);
    
    cout << resultado.ToString();

    return resultado;
}

Personaje CargarDatos(string datos)
{
    Personaje resultado(datos);
    return resultado;
}

void MostrarSalud(const Personaje & npc)
{
    cout << npc.nombre << " tiene " << npc.salud << " PS." << endl << endl;
}

void RestaurarSalud(Personaje & npc)
{
    npc.salud = npc.vida;
}

void SumarRacha(Personaje & npc)
{
    npc.racha++;
}
