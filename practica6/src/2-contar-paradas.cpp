/**
 * 
 * AUTOR: Pablo Lanero Perez
 * 
 */

#include <iostream>
#include <string>
#include "iomanip"
#include "iostream"
#include "parada-programada.hpp"
#include "pedir-directorio.hpp"

using namespace std;

/*
 * Pre:  «paradasProgramadasPorHora» es un vector de 24 componentes en el que
 *       cada componente «i» (0 <= i < 24) contiene el número de paradas
 *       programadas en la estación «estacion» entre las i:00 y las i:59, y
 *       «numParadas» es el número total de paradas en dicha estación.
 * Post: Escribe por pantalla el número total de paradas en la estación
 *       «estacion». Si «numParadas» > 0, muestra además el desglose por horas
 *       desde las 00:00 hasta las 24:00.
 */
void imprimirResultado(unsigned estacion, unsigned paradasProgramadasPorHora[], unsigned numParadas){
    cout << "Numero de paradas en la estacion " << estacion << ": " << numParadas << endl;
    if(numParadas > 0){
        cout << "Desglose por horas:" << endl;
        for(unsigned i = 0; i <24; i++){
            cout << setw(2) << setfill('0') << right << i << ':' << "00" << " - " << setw(2) << setfill('0') << i+1 << ':' << "00"
                 << setw(10) << setfill(' ') << right  << paradasProgramadasPorHora[i] << endl;
        }
    }
}

/*
 * Programa que pide al usuario un directorio de datos y el código de una
 * estación, contabiliza las paradas programadas en esa estación por franja
 * horaria y muestra el resultado por pantalla.
 */
int main(){
    string nomFichParadas, nomFichEstaciones;
    pedirDirectorio(nomFichParadas, nomFichEstaciones);
    cout << "Escriba el código de una estación: ";
    unsigned codigoEstacion;
    cin >> codigoEstacion;
    cout << endl;
    unsigned paradasProgramadasPorHora[24] = {0,0,0,0,0,0,0,0,0,0,0,
                                             0,0,0,0,0,0,0,0,0,
                                             0,0,0,0};
    unsigned numParadas=0;
    bool lecturaOk;
    contarParadasProgramadas(nomFichParadas, codigoEstacion, numParadas, paradasProgramadasPorHora, lecturaOk);
    imprimirResultado(codigoEstacion, paradasProgramadasPorHora, numParadas);
}