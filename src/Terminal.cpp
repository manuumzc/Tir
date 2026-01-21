/*Demo terminal*/

#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstdio>
#include <vector>
#include <sstream>

#include "Arma.h"
#include "GeneradorAleatorioEnteros.h"
#include "Personaje.h"
#include "CodDec.h"

using namespace std;

void MostrarAdmin();
void ProcesarComando(const string& comando, bool & personaje_cargado, string & nombre);

int main(int argc, char** argv) {

    cout << "|| TERMINAL ||" << endl << endl;
    
    int cont = 0;
    int contraseña = 0;
    
    do {
        cout << "Introduce la contraseña del usuario admin: ";
        cin >> contraseña;

        if (contraseña != 812) {
            cont++;
            cout << endl << "Contraseña incorrecta. Te quedan " << 5 - cont  
                 << " intentos." << endl;
            if (cont == 5) {
                cout << "Demasiados intentos fallidos. Saliendo..." << endl;

                // Para que haga un clear antes del exit
                
                for (int i = 0; i < 30; i++)
                    cout << endl;

                exit(1);
            }
        }
    } while (contraseña != 9513);
    
    cout << "✔️  Acceso concedido. Modo administrador activado." << endl;
    MostrarAdmin();

    string comando;
    cin.ignore(); // Limpiar el buffer del cin anterior
    bool finalizar = false;
    string nombre = " ";
    bool personaje_cargado = false;

    while (!finalizar) {
        cout << "\nadmin> ";
        getline(cin, comando);
        
        if (comando == "exit") {
            cout << "Saliendo del modo administrador..." << endl;
            finalizar = true;
        }
        else
            ProcesarComando(comando, personaje_cargado, nombre);
    }

    return 0;
}

void MostrarAdmin() {
    cout << "\n";
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║                  🛠️  AYUDA DE COMANDOS ROOT                   ║\n";
    cout << "╠════════════════════════════╦═════════════════════════════════╣\n";
    cout << "║         COMANDO            ║          DESCRIPCIÓN            ║\n";
    cout << "╠════════════════════════════╬═════════════════════════════════╣\n";
    cout << "║  🔵 help                   ║ Muestra este menú de ayuda      ║\n";
    cout << "║  🔴 exit                   ║ Salir del modo administrador    ║\n";
    cout << "╠════════════════════════════╬═════════════════════════════════╣\n";
    cout << "║  ❤️  setvida <valor>        ║ Establece salud máxima          ║\n";
    cout << "║  📈 setnivel <valor>       ║ Cambia el nivel del personaje   ║\n";
    cout << "║  ⚔️  setataque <valor>      ║ Modifica el ataque base         ║\n";
    cout << "║  🛡️  setdefensa <valor>     ║ Modifica la defensa base        ║\n";
    cout << "╠════════════════════════════╬═════════════════════════════════╣\n";
    cout << "║  💰 givexp <valor>         ║ Añade experiencia               ║\n";
    cout << "║  🔥 setracha <valor>       ║ Cambia racha de victorias       ║\n";
    cout << "╠════════════════════════════╬═════════════════════════════════╣\n";
    cout << "║  📜 list                   ║ Muestra todas las estadísticas  ║\n";
    cout << "║  📟 load <nombre>          ║ Carga el personaje              ║\n";
    cout << "║  💾 save                   ║ Guarda los cambios en archivo   ║\n";
    cout << "║  🗑️ delete <nombre>         ║ Elimina un personaje guardado   ║\n";
    cout << "╠════════════════════════════╬═════════════════════════════════╣\n";
    cout << "║  ⚙️  debug                  ║ Genera un fichero de personaje  ║\n";
    cout << "║  🫧  clear                 ║ Elimina lo que hay en pantalla  ║\n";
    cout << "╚════════════════════════════╩═════════════════════════════════╝\n";
    cout << "\n📌 EJEMPLOS DE USO:\n";
    cout << "  • setvida 150             Establece salud máxima a 150\n";
    cout << "  • givexp 500              Añade 500 puntos de experiencia\n";
    cout << "  • delete Manu       Elimina el personaje 'Guerrero'\n";
    cout << "  • setataque 30            Configura ataque base a 30\n";
    cout << "\n";
}

void ProcesarComando(const string& comando, bool & personaje_cargado, string & nombre) {
    vector<string> partes;
    stringstream ss(comando);
    string token;
    
    while (ss >> token)
        partes.push_back(token); // partes[0] == comando
    
    //Mantener el personaje cargado entre comandos

    Personaje jugador;
    string archivoDatos;

    if(personaje_cargado){
        archivoDatos = "DatosPersonaje[" + nombre + "].tir";
        //ERROR AQUI;
        Decodifica(archivoDatos);
        jugador = CargarDatos(archivoDatos);
    }

    //Comprabar load antes de lo de abajo

    if (partes[0] == "list" || partes[0] == "save" ||
        partes[0] == "setvida" || partes[0] == "setnivel" || 
        partes[0] == "setataque" || partes[0] == "givexp" || 
        partes[0] == "setracha"){

        if(!personaje_cargado){
            cout << "Debes cargar un personaje con load";
            return;
        }
    }


    if (partes.empty()) return;

    //Help

    if (partes[0] == "help")
        MostrarAdmin();
    

    // SetVida

    else if (partes[0] == "setvida" && partes.size() == 2) {
        try {
            int vida = stoi(partes[1]);
            jugador.SetVida(vida);
            jugador.SetSalud(vida);
            cout << "Vida establecida a " << vida << endl;
        } catch (...) {
            cout << "Error: Valor inválido para vida" << endl;
        }
    }

    //SetNivel

    else if (partes[0] == "setnivel" && partes.size() == 2) {
        try {
            int nivel = stoi(partes[1]);
            jugador.SetNivel(nivel);
            cout << "Nivel establecida a " << nivel << endl;
        } catch (...) {
            cout << "Error: Valor inválido para nivel" << endl;
        }
    }

    //SetAtaque

    else if (partes[0] == "setataque" && partes.size() == 2) {
        try {
            int ataque = stoi(partes[1]);
            jugador.SetAtaque(ataque);
            cout << "Ataque establecido a " << ataque << endl;
        } catch (...) {
            cout << "Error: Valor inválido para ataque" << endl;
        }
    }

    //givexp

    else if (partes[0] == "givexp" && partes.size() == 2) {
        try {
            int experiencia = stoi(partes[1]);
            jugador.SetExperiencia(jugador.GetExperiencia() + experiencia);
            cout << "Experiencia añadida " << experiencia << endl;
        } catch (...) {
            cout << "Error: Valor inválido para experiencia" << endl;
        }
    }

    //SetRacha

    else if (partes[0] == "setracha" && partes.size() == 2) {
        try {
            int racha = stoi(partes[1]);
            jugador.SetRacha(racha);
            cout << "Racha establecia a " << racha << endl;
        } catch (...) {
            cout << "Error: Valor inválido para racha" << endl;
        }
    }

    //Lista

    else if (partes[0] == "list") 
        cout << jugador.ToString() << endl;
    

    //Cargar personaje

    else if (partes[0] == "load" && partes.size() == 2) {
        if (nombre != partes[1] && nombre != " "){
            jugador.GuardarDatos();
            archivoDatos = "DatosPersonaje[" + nombre + "].tir";
            Codifica(archivoDatos);
        }
        nombre = partes[1];
        archivoDatos = "DatosPersonaje[" + nombre + "].tir";
        Decodifica(archivoDatos);
        jugador = CargarDatos(archivoDatos);
        personaje_cargado = true;
    }

    //Guardar

    else if (partes[0] == "save") {
        if (!personaje_cargado){
            cout << "Tienes que usar load para cargar un personaje." << endl;
            return;
        }
        jugador.GuardarDatos();
        Codifica(archivoDatos);
        cout << "Datos guardados correctamente" << endl;
    }

    //Eliminar personajes

    else if (partes[0] == "delete" && partes.size() == 2) {
        try {
            string eliminar = "DatosPersonaje[" + partes[1] + "].tir";
            remove(eliminar.c_str());
            cout << "Personaje " << partes[1] << " eliminado." << endl;
        } catch (...) {
            cout << "Error: No se puede eliminar el personaje" << endl;
        }
    }

    //Personaje vacío

    else if (partes[0] == "debug") {
        try {
            Personaje test(1, 0, "test");
            test.GuardarDatos();
            Codifica("DatosPersonaje[test].tir");
        } catch (...) {
            cout << "Error: No se puede crear el debug" << endl;
        }
    }

    //Clear

    else if (partes[0] == "clear") {
        try {
            for(int i = 0; i < 30; i++)
                cout << endl;
        } catch (...) {
            cout << "Error: No funciona el clear (ns pq)" << endl;
        }
    }

    //jeje

    else if (partes[0] == "isk") {
        try {
            Personaje null(10000, 10000, "isk");
            null.GuardarDatos();
            Codifica("DatosPersonaje[isk].tir");
        } catch (...) {
            cout << "Error: Esto no puede pasar, creía." << endl;
        }
    }

    //No reconocido

    else 
        cout << "Comando no reconocido. Escribe 'help' para ver los comandos disponibles." << endl;

    if(personaje_cargado){
        jugador.GuardarDatos();
        Codifica(archivoDatos);
    }
}

