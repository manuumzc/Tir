#ifndef GENERADOR_ALEATORIO_ENTEROS_H
#define GENERADOR_ALEATORIO_ENTEROS_H
#include <chrono>
#include <random>
#include <iostream>

using namespace std;

class GeneradorAleatorioEnteros
{  
private:
	
	mt19937 generador_mersenne;    // Mersenne twister
	uniform_int_distribution<int>  distribucion_uniforme;
		
	long long Nanosec();
	
public:
		
	GeneradorAleatorioEnteros();
	
	GeneradorAleatorioEnteros(int min, int max);
		
	int Siguiente();
};

#endif