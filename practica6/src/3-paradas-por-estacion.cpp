#include <iostream>
#include <string>
#include "estacion.hpp"
#include "pedir-directorio.hpp"
#include "parada-programada.hpp"

using namespace std;

void obtenerParadasPorEstacion(Estacion estaciones[], const unsigned numEstaciones, const string nomFicheroParadas){
    bool lecturaOk = true;
    for(unsigned i = 0; i < numEstaciones && lecturaOk; i++){
        unsigned paradasProgramadasPorHora[24] = {};
        /**
         * Lo mas optimo seria leer todas las paradas y guardarlas en un vector, pero creo que no seria lo mas optimo
         * y tampoco quiero modificar tanto los ficheros que he entregado en practicas anteriores
         */
        contarParadasProgramadas(nomFicheroParadas,estaciones[i].codigo, estaciones[i].paradasProgramadas, paradasProgramadasPorHora,lecturaOk);
    }
    if(!lecturaOk){
        cerr << "Ha surgido un error al leer las paradas, revise por favor que exista el archivo y/o directorio" << endl;;
    }
}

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

void imprimirEstaciones(const Estacion estaciones[], const unsigned numEstaciones){
    cout << "Numero de estaciones: " << numEstaciones << endl;

    for(unsigned i = 0; i < numEstaciones; i++){
        mostrar(estaciones[i]);
        cout << endl;
    }
}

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