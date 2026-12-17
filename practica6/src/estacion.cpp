#include <iostream>
#include <string>
#include "estacion.hpp"
#include <fstream>
#include <iomanip>
using namespace std;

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


void intercambiar(Estacion &estacion1, Estacion &estacion2){
    Estacion aux = estacion1;
    estacion1 = estacion2;
    estacion2 = aux;
}


void mostrar(const Estacion estacion){
    cout << setw(10) << right << estacion.paradasProgramadas << setw(10) << right << estacion.codigo << " " << left << estacion.nombre;
}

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

int buscar(const Estacion estaciones[], const unsigned codEstacion){
    for(unsigned i = 0; i < MAX_NUM_ESTACIONES; i++){
        if(estaciones[i].codigo == codEstacion){
            return i;
        }
    }
    return -1;
}