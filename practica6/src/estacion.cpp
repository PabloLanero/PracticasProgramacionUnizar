/******************************************************************************
 * Programación 1. Práctica 6
 * Autores: Miguel Ángel Latre
 * Modificado por: Pablo Lanero Perez
 * Resumen: Fichero de implementación «estacion.cpp» del módulo «estacion» para
 *          trabajar con registros que almacenan la información disponible sobre
 *          estaciones de tren y que permiten contabilizar el número de paradas
 *          programadas en cada estación.
 * Licencia: CC BY-NC-SA 4.0
 *****************************************************************************/

#include <iostream>
#include <string>
#include "estacion.hpp"
#include <fstream>
#include <iomanip>
using namespace std;

/* 
 * Pre:  «nombreFichero» es el nombre de un fichero de texto que sigue el
 *       formato de la regla <estaciones> establecida en el enunciado.
 *       Estaciones tiene al menos tantas componentes como estaciones hay en el
 *       fichero «nombreFichero». Los valores de «numEstaciones» y «lecturaOk»
 *       no están definidos.
 * Post: Si el fichero «nombreFichero» existe y puede leerse de él, copia en
 *       las primeras componentes del vector «estaciones» los datos de las
 *       estaciones del fichero «nombreFichero»; asigna a «numEstaciones» el
 *       número de estaciones copiadas en el vector «estaciones» y al parámetro
 *       «lecturaOk» el valor «true». Si el fichero «nombreFichero» no existe,
 *       escribe un mensaje de error en «cerr» para informar de ello al
 *       usuario y asigna al parámetro «lecturaOk» el valor «false».
 */
void leerEstaciones(const string nombreFichero,
                    Estacion estaciones[], 
                    unsigned &numEstaciones, 
                    bool &lecturaOk){
    ifstream f(nombreFichero);
    numEstaciones = 0;
    lecturaOk = false;
    if(f.is_open()){
        char delimitador;
        string saltarCabecera;
        getline(f, saltarCabecera);
        bool finDeArchivo = true;
        while( finDeArchivo && numEstaciones < MAX_NUM_ESTACIONES){
            f >> estaciones[numEstaciones].codigo >> delimitador;
            getline(f, estaciones[numEstaciones].nombre, ',');
            getline(f, estaciones[numEstaciones].latitud, ',');
            getline(f, estaciones[numEstaciones].longitud, ',');
            f >> estaciones[numEstaciones].accesibilidad;
            numEstaciones++;
            getline(f, saltarCabecera);
            finDeArchivo = !f.eof();
        }
        lecturaOk = true;
    }else{
        cerr << "El nombre del fichero no existe " << endl;
    }
}


/*
 * Pre:  estacion1 = X y estacion2 = Y
 * Post: estacion1 = Y y estacion2 = X
 */
void intercambiar(Estacion &estacion1, Estacion &estacion2){
    Estacion aux = estacion1;
    estacion1 = estacion2;
    estacion2 = aux;
}


/*
 * Pre:  ---
 * Post: Escribe una línea en la pantalla que contiene la siguiente información
 *       del registro «estacion»: número de paradas programadas, código y
 *       nombre de la estación, escrita en ese orden y utilizando un mínimo de
 *       10 caracteres para los datos del número de paradas programadas y del
 *       código.
 */
void mostrar(const Estacion estacion){
    cout << setw(10) << right << estacion.paradasProgramadas << setw(10) << right << estacion.codigo << " " << left << estacion.nombre;
}

/* 
 * Pre:  «nombreFichero» es el nombre de un fichero de texto que sigue el
 *       formato de la regla <estaciones> establecida en el enunciado. Los
 *       valores de «estacion», «encontrado» y «lecturaOk» no están definidos.
 * Post: Si el fichero «nombreFichero» existe y puede leerse de él, asigna a
 *       «lecturaOk» el valor «true». Si, además, hay información en el fichero
 *       sobre una estación de código «codEstacion», asigna a «estacion» los
 *       datos de esa estación y a «encontrado» el valor «true». Si no hay
 *       información sobre una estación de código «codEstacion», asigna a
 *       «encontrado» el valor «false». Si el fichero «nombreFichero» no
 *       existe, escribe un mensaje de error en «cerr» para informar de ello al
 *       usuario y asigna al parámetro «lecturaOk» el valor «false».
 */
void buscarEstacion(const string nombreFichero, 
                    const unsigned codEstacion,
                    Estacion &estacion, 
                    bool &encontrado, 
                    bool &lecturaOk){
    Estacion estaciones[MAX_NUM_ESTACIONES];
    unsigned cantidadEstaciones;
    leerEstaciones(nombreFichero, estaciones,cantidadEstaciones, lecturaOk);
    
    unsigned contador = 0;
    encontrado = false;
    while(contador < cantidadEstaciones && !encontrado){
        if(estaciones[contador].codigo == codEstacion){
            estacion = estaciones[contador];
            encontrado = true;
        }
        contador++;
    };
}

/*
 * Pre:  Existe una componente del vector «estaciones» que tiene por código de
 *       estación «codEstacion».
 * Post: Devuelve el índice de la componente de «estaciones» que tiene por
 *       código de estación «codEstacion».
 */
int buscar(const Estacion estaciones[], const unsigned codEstacion){
    for(unsigned i = 0; i < MAX_NUM_ESTACIONES; i++){
        if(estaciones[i].codigo == codEstacion){
            return i;
        }
    }
    return -1;
}