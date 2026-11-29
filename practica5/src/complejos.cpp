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
struct complejo
{
    double parteReal, parteImaginaria;
};

void imprimirComplejo(const complejo comp){
    cout << fixed << setprecision(2) << comp.parteReal;
    if (comp.parteImaginaria >= 0){
        cout << '+';
    }
    cout << fixed << setprecision(2) << comp.parteImaginaria<<'i';
}

double calcularModulo(const complejo complejo){
    return sqrt(complejo.parteReal*complejo.parteReal + complejo.parteImaginaria*complejo.parteImaginaria);
}

struct intervalo
{
    double x, y;
    double distancia;
};

void pedirDatos(intervalo &tramo){
    do{
        cout << "Introduce los límites del intervalo (x < y): ";
        cin >> tramo.x;
        cin >> tramo.y;
    }while(tramo.x > tramo.y);
    tramo.distancia = abs(tramo.x) + abs(tramo.y);
};

void generarComplejos(complejo complejos[], const intervalo tramo){
    cout << "Números complejos generados: " << endl;
    for(unsigned i = 0; i < CANTIDAD_COMPLEJOS; i++){
        double parteReal = tramo.x + (double(rand())/ RAND_MAX) * tramo.distancia;
        double parteImaginaria = tramo.x + (double(rand())/ RAND_MAX) * tramo.distancia;
        complejos[i].parteReal = parteReal;
        complejos[i].parteImaginaria = parteImaginaria;
        imprimirComplejo(complejos[i]);
        if(i != CANTIDAD_COMPLEJOS -1){
            cout << ", ";
        }
    }
    cout << endl << endl;
};

/**
 * Asumimos que NO esta ordenado el vector de entrada
 */
void buscarComplejoMayoryMenorModulo(const complejo complejos[]){
    unsigned indiceMayorModulo= 0, indiceMenorModulo = 0 ;
    double moduloBase = calcularModulo(complejos[0]);
    double mayorModulo = moduloBase, menorModulo = moduloBase;
    for (unsigned i = 1; i < CANTIDAD_COMPLEJOS; i++){
        double moduloComplejo = calcularModulo(complejos[i]);
        // Comprobamos si es mayor
        if(mayorModulo < moduloComplejo){
            indiceMayorModulo = i;
            mayorModulo = moduloComplejo;
        }
        // Comprovamos si es menor
        if(menorModulo > moduloComplejo){
            indiceMenorModulo = i;
            menorModulo = moduloComplejo;
        }
    }
    cout << "Números complejos de mayor y menor módulo, respectivamente: " << endl;
    imprimirComplejo(complejos[indiceMayorModulo]);
    cout << " y ";
    imprimirComplejo(complejos[indiceMenorModulo]);
    cout << endl;
}

void sumarComplejos(complejo complejos[]){
    complejo resultado = complejos[0];
    for (unsigned i = 1; i < CANTIDAD_COMPLEJOS; i++){
        resultado.parteReal += complejos[i].parteReal;
        resultado.parteImaginaria += complejos[i].parteImaginaria;
    }
    cout << "Suma:" << endl;
    imprimirComplejo(resultado);
    cout << endl;
}

int main() {
    intervalo tramo;
    complejo vectorComplejos[CANTIDAD_COMPLEJOS];
    pedirDatos(tramo);
    generarComplejos(vectorComplejos, tramo);
    buscarComplejoMayoryMenorModulo(vectorComplejos);
    sumarComplejos(vectorComplejos);
    return 0;
}
