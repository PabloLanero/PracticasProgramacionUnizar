/******************************************************************************
 * Programación 1. Práctica 6
 * Autores: Miguel Ángel Latre
 * Modificado por: Pablo Lanero Perez
 * Resumen: Fichero de implementación «parada-programada.cpp» del módulo
 *          «parada-programada» para trabajar con registros que representan
 *          paradas programadas de trenes en una estación.
 * Licencia: CC BY-NC-SA 4.0
 *****************************************************************************/

#include "./parada-programada.hpp"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

/*
 * Pre:  El flujo «f» está asociado con un fichero de texto con el formato
 *       establecido por la regla <paradas-programadas> del enunciado y en
 *       disposición de leer desde el principio de una línea distinta a la de
 *       la cabecera.
 * Post: Intenta leer la línea mencionada en la precondición y, si no se
 *       terminan los datos del fichero en dicho intento, almacena en los
 *       campos adecuados del parámetro «parada» el código de servicio, la hora
 *       de llegada, la hora de salida, el código de la estación y el orden de
 *       parada que aparecen reflejadas en la línea leída. Deja el flujo «f» en
 *       disposición de leer desde el principio de la siguiente línea a la
 *       leída. Devuelve «true» si no se han terminado los datos del fichero en
 *       el intento de lectura y «false» en caso contrario.
 */
bool leerParadaProgramada(istream &f, ParadaProgramada &parada){
    if (f.eof()){
        return false;
    }
    // Codigo servicio
    getline(f,parada.codigoServicio, ',');
    // Hora llegada
    unsigned hora, minutos, segundos;
    char dosPuntos, coma;
    f >> hora >> dosPuntos >> minutos >> dosPuntos >> segundos >> coma;
    parada.horaLlegada = hora*10000;
    parada.horaLlegada += minutos*100;
    parada.horaLlegada += segundos;

    // Hora salida
    f >> hora >> dosPuntos >> minutos >> dosPuntos >> segundos >> coma;
    parada.horaSalida = hora*10000;
    parada.horaSalida += minutos*100;
    parada.horaSalida += segundos;

    // Codigo estacion
    f >> parada.codigoEstacion >> coma;

    // orden de la parada
    f >> parada.ordenParada ;

    // Si todo ha ido bien
    return true;
}


/*
 * Pre:  La cadena de caracteres «rutaFichero» representa la ruta de acceso y
 *       el nombre de un fichero de texto con el formato establecido por la
 *       regla <paradas-programadas> del enunciado. El vector
 *       «paradasProgramadasPorHora» tiene exactamente 24 componentes.
 * Post: Si el fichero de nombre «rutaFichero» se puede abrir y leer
 *       correctamente, asigna a «lecturaOk» el valor «true»; a «numParadas»,
 *       el número de paradas programadas en la estación de código
 *       «codEstacion» según el contenido del fichero de nombre «rutaFichero» y
 *       a cada componente «paradasProgramadasPorHora[i]», el número de paradas
 *       programadas en la estación de código «codEstacion» con salidas
 *       comprendidas entre las i:00 y las i:59.
 *       En caso contrario, asigna a «lecturaOk» el valor «false».
 */
void contarParadasProgramadas(const string rutaFichero, 
                              const unsigned codEstacion, unsigned &numParadas, 
                              unsigned paradasProgramadasPorHora[], 
                              bool &lecturaOk){
    ifstream f(rutaFichero);
    if(f.is_open()){
        ParadaProgramada parada;
        // Nos saltamos la cabecera
        string cabecera;
        getline(f,cabecera);
        while(leerParadaProgramada(f, parada)){
            if(parada.codigoEstacion == codEstacion){
                numParadas++;
                paradasProgramadasPorHora[parada.horaSalida/10000%24]++; 
            }

        }
        lecturaOk = true;
    }
}