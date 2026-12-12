/**
 * 
 * AUTOR: Pablo Lanero Perez
 * 
 */


#include <iostream>
#include <string>
#include <fstream>

using namespace std;

const unsigned LINEAS_A_LEER_DE_STOPS = 3;
const unsigned LINEAS_A_LEER_DE_STOP_TIME = 10;
const unsigned LINEAS_A_LEER_DE_STOPS_200 = 23;
const unsigned LINEAS_A_LEER_DE_STOP_TIME_200 = 200;
/*
 * Pre:  «lineasALeer» > 0. «ficheroALeer» es la ruta de un fichero de texto
 *       existente con al menos «lineasALeer» líneas y «ficheroAEscribir» es la
 *       ruta del fichero donde se escribirán los datos leídos.
 * Post: Si «ficheroALeer» se puede abrir correctamente, lee sus primeras
 *       «lineasALeer» líneas, las escribe en «ficheroAEscribir» (sin salto de
 *       línea tras la última) y muestra por pantalla un mensaje confirmando la
 *       operación. En caso contrario, muestra por pantalla un mensaje indicando
 *       que uno de los ficheros no se ha podido abrir.
 */
void moverDatos(const string ficheroALeer, const string ficheroAEscribir, const unsigned lineasALeer){
    fstream dataInput(ficheroALeer);
    fstream dataOutput(ficheroAEscribir);
    if(dataInput.is_open()){
        for(unsigned i = 0; i < lineasALeer; i++) {
            string linea;
            getline(dataInput, linea);
            dataOutput << linea;
            if(i != lineasALeer -1) dataOutput << '\n';
        }
        cout << "El fichero " << ficheroALeer << " se ha escrito en " << ficheroAEscribir << endl;        
    }else{
        cout << "Uno de los ficheros no se ha podido abrir" << endl;
    }
}

/*
 * Programa que extrae un subconjunto de líneas de los ficheros de datos de
 * cercanías y ave para generar los ficheros de prueba en «data/test-10» y
 * «data/test-200».
 */
int main(){
    moverDatos("data/cercanias/stops.txt","data/test-10/stops.txt", LINEAS_A_LEER_DE_STOPS);
    moverDatos("data/cercanias/stop_times.txt","data/test-10/stop_times.txt", LINEAS_A_LEER_DE_STOP_TIME);
    moverDatos("data/ave/stops.txt","data/test-200/stops.txt", LINEAS_A_LEER_DE_STOPS_200);
    moverDatos("data/ave/stop_times.txt","data/test-200/stop_times.txt", LINEAS_A_LEER_DE_STOP_TIME_200);
}