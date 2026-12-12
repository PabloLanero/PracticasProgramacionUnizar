/**
 * AUTOR: Pablo Lanero Perez
 */

#include <iostream>
#include <string>
#include "pedir-directorio.hpp"

using namespace std;

/*
 * Pre:  ---
 * Post: Solicita al usuario el nombre de un directorio que contiene los datos
 *       en formato GTFS con los que quiere trabajar el usuario, lo lee de
 *       teclado y asigna a «nomFichParadas» una ruta de acceso relativa al
 *       fichero "stop_times.txt" del subdirectorio elegido por el usuario del
 *       directorio "data" y a «nomFichEstaciones» una ruta relativa similar
 *       para el fichero "stops.txt".
 *
 *       Por ejemplo, si el usuario escribe "ave", «nomFichParadas» tendrá el
 *       valor "data/ave/stop_times.txt" y «nomFichEstaciones»,
 *       "data/ave/stops.txt".
 */
void pedirDirectorio(string &nomFichParadas, string &nomFichEstaciones){
    cout << "Escriba el nombre de un directorio: ";
    string directorio;
    cin >> directorio;
    nomFichParadas = RUTA_DATOS + directorio + NOM_FICH_PARADAS;
    nomFichEstaciones = RUTA_DATOS + directorio + NOM_FICH_ESTACIONES;
    cout << endl;
}