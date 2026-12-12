#include <iostream>
#include <string>
#include "pedir-directorio.hpp"

using namespace std;

void pedirDirectorio(string &nomFichParadas, string &nomFichEstaciones){
    cout << "Escribe la carpeta de la que quieres leer los datos de paradas: ";
    cin >> nomFichParadas;
    nomFichParadas = RUTA_DATOS + nomFichParadas + NOM_FICH_PARADAS;
    cout << "Escribe la carpeta de la que quieres leer los datos de estaciones: ";
    cin >> nomFichEstaciones;
    nomFichParadas = RUTA_DATOS + nomFichEstaciones + NOM_FICH_ESTACIONES;
    
}