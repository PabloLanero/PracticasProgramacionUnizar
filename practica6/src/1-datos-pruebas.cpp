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
const unsigned LINEAS_A_LEER_DE_STOPS = 23;
const unsigned LINEAS_A_LEER_DE_STOP_TIME = 200;
/**
 * Pre: Metodo que lee una cantidad de lineas indicadas de un fichero indicado
 * y las reescribe en otro fichero indicado por el parametro fichero a Escribir 
 * Post: 
 */
void moverDatos(const string ficheroALeer, const string ficheroAEscribir, const unsigned lineasALeer){
    fstream dataInput(ficheroALeer);
    fstream dataOutput(ficheroAEscribir);
    if(dataInput.is_open() && dataOutput.is_open()){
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

int main(){
    moverDatos("data/cercanias/stops.txt","data/test-10/stops.txt", LINEAS_A_LEER_DE_STOPS);
    moverDatos("data/cercanias/stop_times.txt","data/test-10/stop_times.txt", LINEAS_A_LEER_DE_STOP_TIME);
    moverDatos("data/ave/stops.txt","data/test-200/stops.txt", LINEAS_A_LEER_DE_STOPS);
    moverDatos("data/ave/stop_times.txt","data/test-200/stop_times.txt", LINEAS_A_LEER_DE_STOP_TIME);
}