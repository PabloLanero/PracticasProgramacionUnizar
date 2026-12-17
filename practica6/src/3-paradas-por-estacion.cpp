/******************************************************************************
 * Programación 1. Práctica 6
 * Autor: Pablo Lanero Perez
 * Resumen: Programa que solicita al usuario un directorio con datos GTFS y
 *          muestra el número total de estaciones y el listado ordenado de mayor
 *          a menor según el número de paradas programadas.
 * Licencia: CC BY-NC-SA 4.0
 *****************************************************************************/

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include "estacion.hpp"
#include "pedir-directorio.hpp"
#include "parada-programada.hpp"

using namespace std;

/*
 * Pre:  «estaciones» tiene «numEstaciones» componentes inicializadas con los
 *       datos de las estaciones y su campo «paradasProgramadas» a 0.
 *       «nomFicheroParadas» es la ruta de acceso a un fichero de texto con el
 *       formato de la regla <paradas-programadas> del enunciado.
 * Post: Contabiliza en el campo «paradasProgramadas» de cada componente de
 *       «estaciones» el número de paradas programadas correspondientes a su
 *       código de estación en «nomFicheroParadas». Si falla la apertura del
 *       fichero, muestra un mensaje de error por «cerr».
 */
void obtenerParadasPorEstacion(Estacion estaciones[], const unsigned numEstaciones, const string nomFicheroParadas){
    ifstream f(nomFicheroParadas);
    if(f.is_open()){
        string cabecera;
        getline(f, cabecera);
        ParadaProgramada parada;
        while(leerParadaProgramada(f, parada)){
            int indice = buscar(estaciones, parada.codigoEstacion);
            if(indice >= 0 && unsigned(indice) < numEstaciones){
                estaciones[indice].paradasProgramadas++;
            }
        }
    }else{
        cerr << "Ha surgido un error al leer las paradas, revise por favor que exista el archivo y/o directorio" << endl;
    }
}

/*
 * Pre:  «estaciones» tiene «numEstaciones» componentes válidas.
 * Post: Ordena de mayor a menor según su campo «paradasProgramadas» las
 *       componentes de «estaciones» con número de paradas distinto de cero.
 */
void ordernarEstaciones(Estacion estaciones[], const unsigned numEstaciones ){
    bool soloQuedanCeros = false;
    for(unsigned i = 0; i < numEstaciones && !soloQuedanCeros; i++){
        for(unsigned j = i; j < numEstaciones && !soloQuedanCeros; j++){
            if(estaciones[i].paradasProgramadas < estaciones[j].paradasProgramadas){
                intercambiar(estaciones[i], estaciones[j]);
            }
        }
        soloQuedanCeros = estaciones[i].paradasProgramadas == 0;
    }
}

/*
 * Pre:  «estaciones» tiene «numEstaciones» componentes válidas.
 * Post: Escribe por pantalla el número total de estaciones y muestra una línea
 *       por cada estación del vector «estaciones».
 */
void imprimirEstaciones(const Estacion estaciones[], const unsigned numEstaciones){
    cout << "Número estaciones: " << numEstaciones << endl << endl;
    cout << setw(10) << right << "Paradas"
         << setw(11) << right << "Código" << " "
         << left << "Nombre de la estación" << endl;
    cout << " " << setfill('=') << setw(9) << "" << " "
         << setw(9) << "" << " "
         << setw(49) << "" << setfill(' ') << endl;

    for(unsigned i = 0; i < numEstaciones && i < 15; i++){
        mostrar(estaciones[i]);
        cout << endl;
    }
}

/*
 * Programa que pide al usuario el nombre de un directorio GTFS, lee las
 * estaciones y sus paradas programadas, las ordena y las muestra por pantalla.
 */
int main(){
    string nomFicheroParadas, nomFicheroEstaciones;
    pedirDirectorio(nomFicheroParadas, nomFicheroEstaciones);
    Estacion estaciones[MAX_NUM_ESTACIONES];
    unsigned numEstaciones;
    bool lecturaOk;
    leerEstaciones(nomFicheroEstaciones, estaciones, numEstaciones, lecturaOk);
    if(lecturaOk){
        obtenerParadasPorEstacion(estaciones, numEstaciones, nomFicheroParadas);
        ordernarEstaciones(estaciones, numEstaciones);
        imprimirEstaciones(estaciones, numEstaciones);      
    }
}