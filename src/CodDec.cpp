// Funciones que codifican y decodifican un archivo de texto
#include "CodDec.h"

#include <fstream>
#include <iostream>
using namespace std;

void Decodifica(const string nombreArchivo) {
    fstream archivo(nombreArchivo, ios::in | ios::out | ios::binary);
    if (!archivo) {
        cerr << "Error al abrir el archivo para decodificar.\n";
        return;
    }
    char byte;
    streampos pos;
    while (archivo.get(byte)) {
        pos = archivo.tellg();
        byte -= 812;
        archivo.seekp(pos - streamoff(1)); // Para que no salte el warning (cast)
        archivo.put(byte);
    }
    archivo.close();
}

void Codifica(const string nombreArchivo) {
    fstream archivo(nombreArchivo, ios::in | ios::out | ios::binary);
    if (!archivo) {
        cerr << "Error al abrir el archivo para codificar.\n";
        return;
    }

    char byte;
    streampos pos;
    while (archivo.get(byte)) {
        pos = archivo.tellg();
        byte += 812;
        archivo.seekp(pos - streamoff(1)); // Para que no salte el warning (cast)
        archivo.put(byte);
    }
    archivo.close();
}