/******************************************************************************
 * Programación 1. Práctica 5
 * Autor: Pablo Lanero Perez
 * Resumen: Fichero de implementación del módulo principal del programa que 
 *          trabaja con números complejos.
 * Nota: El código de este programa no está repartido en varios módulos, por lo
 *       que se puede utilizar la extensión Code Runner de VSC para ejecutarlo.
 *       No obstante, se ha configurado el fichero «Makefile» para poder 
 *       compilarlo y se han definido tareas de VSC para compilarlo, ejecutarlo
 *       y depurarlo.
 *       Para compilarlo, se puede ejecutar el comando
 *           make complejos
 *       o ejecutar la tarea "Compilar «complejos»" de VSC
 * 
 *       Para ejecutarlo, una vez compilado, se puede ejecutar el comando
 *           bin/complejos
 *       o, en Windows,
 *           bin\complejos.exe
 *       o ejecutar la tarea "Ejecutar «complejos»" de VSC
 *       o compilarlo y ejecutarlo con la extensión Code Runner (Ctrl+Alt+N).
 *****************************************************************************/

#include <iostream>
#include <cstdlib> // Para generar los numeros aleatorios
#include <iomanip> // Para dar formato a las salidas
#include <cmath> // Para hayar la raiz cuadrada del vector
using namespace std;
const unsigned CANTIDAD_COMPLEJOS = 6;

/**
 * Estructura que representa un numero complejo, formado por parte Real y la parte Imaginaria
 */
struct Complejo
{
    double parteReal, parteImaginaria;
};

/**
 * Pre: Pide un numero complejo
 * Post: Imprimira por pantalla el numero complejo
 */
void imprimirComplejo(const Complejo &complejo){
    cout << noshowpos << fixed << setprecision(2) << complejo.parteReal;
    cout << showpos << complejo.parteImaginaria<<'i';
}

/**
 * Pre: Pide un complejo
 * Post: Devolver el modulo calculado del numero complejo
 */
double calcularModulo(const Complejo &complejo){
    return sqrt(complejo.parteReal*complejo.parteReal + complejo.parteImaginaria*complejo.parteImaginaria);
}

/**
 * Estructura que representa un intervalo entre x e y
 */
struct Intervalo
{
    double x, y;
    double distancia;
};

/**
 * Pre: Solicita una estructura de un intervalo
 * Post: Este metodo pedira al usuario un intervalo entre dos numeros asegurandose de que el primero sea menor que el segundo,
 * añadira los valores a la estructura solicitada y 
 */
void pedirDatos(Intervalo &tramo){
    do{
        cout << "Introduce los límites del intervalo (x < y): ";
        cin >> tramo.x;
        cin >> tramo.y;
    }while(tramo.x >= tramo.y);
    tramo.distancia = tramo.y - tramo.x;
};

/**
 * Pre: «tramo» contiene un intervalo válido con tramo.x < tramo.y y
 *      tramo.distancia = tramo.y - tramo.x.
 * Post: Rellena el vector «complejos» con CANTIDAD_COMPLEJOS números complejos
 *       cuyas partes real e imaginaria se generan aleatoriamente en [tramo.x, tramo.y].
 */
void generarComplejos(Complejo complejos[], const Intervalo &tramo){
    for(unsigned i = 0; i < CANTIDAD_COMPLEJOS; i++){
        double parteReal = tramo.x + (double(rand())/ RAND_MAX) * tramo.distancia;
        double parteImaginaria = tramo.x + (double(rand())/ RAND_MAX) * tramo.distancia;
        complejos[i].parteReal = parteReal;
        complejos[i].parteImaginaria = parteImaginaria;
    }
};

/**
 * Pre: «complejos» contiene CANTIDAD_COMPLEJOS números complejos.
 * Post: Muestra por pantalla los CANTIDAD_COMPLEJOS números complejos del vector
 *       separados por comas.
 */
void imprimir(const Complejo complejos[]){
    cout << "Números complejos generados: " << endl;
    for(unsigned i = 0; i < CANTIDAD_COMPLEJOS; i++){
        imprimirComplejo(complejos[i]);
        if(i != CANTIDAD_COMPLEJOS -1){
            cout << ", ";
        }
    }
    cout << endl << endl;
};

/**
 * Pre: «complejos» contiene CANTIDAD_COMPLEJOS números complejos (CANTIDAD_COMPLEJOS > 0).
 * Post: Asigna a «mayor» el número complejo de «complejos» con mayor módulo y a
 *       «menor» el de menor módulo.
 */
void buscarComplejoMayoryMenorModulo(const Complejo complejos[], Complejo &mayor, Complejo &menor){
    unsigned indiceMayorModulo= 0, indiceMenorModulo = 0 ;
    double moduloBase = calcularModulo(complejos[0]);
    double mayorModulo = moduloBase, menorModulo = moduloBase;
    for (unsigned i = 1; i < CANTIDAD_COMPLEJOS; i++){
        double moduloComplejo = calcularModulo(complejos[i]);
        if(mayorModulo < moduloComplejo){
            // Comprobamos si es mayor
            indiceMayorModulo = i;
            mayorModulo = moduloComplejo;
        } else if(menorModulo > moduloComplejo){
            // Comprovamos si es menor
            indiceMenorModulo = i;
            menorModulo = moduloComplejo;
        }
    }
    mayor = complejos[indiceMayorModulo];
    menor = complejos[indiceMenorModulo];
}

/**
 * Pre: «complejos» contiene CANTIDAD_COMPLEJOS números complejos (CANTIDAD_COMPLEJOS > 0).
 * Post: Devuelve el número complejo resultante de sumar todos los elementos de «complejos».
 */
Complejo sumarComplejos(Complejo complejos[]){
    Complejo resultado = complejos[0];
    for (unsigned i = 1; i < CANTIDAD_COMPLEJOS; i++){
        resultado.parteReal += complejos[i].parteReal;
        resultado.parteImaginaria += complejos[i].parteImaginaria;
    }
    return resultado;
}

int main() {
    Intervalo tramo;
    Complejo vectorComplejos[CANTIDAD_COMPLEJOS];
    pedirDatos(tramo);
    generarComplejos(vectorComplejos, tramo);
    imprimir(vectorComplejos);
    Complejo mayorComplejo, menorComplejo;
    buscarComplejoMayoryMenorModulo(vectorComplejos, mayorComplejo, menorComplejo);
    cout << "Números complejos de mayor y menor módulo, respectivamente: " << endl;
    imprimirComplejo(mayorComplejo);
    cout << " y ";
    imprimirComplejo(menorComplejo);
    cout << endl << endl;
    cout << "Suma:" << endl;
    imprimirComplejo(sumarComplejos(vectorComplejos));
    cout << endl;
    return 0;
}
