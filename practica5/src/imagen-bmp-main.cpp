/******************************************************************************
 * Programación 1. Práctica 5
 * Autores: Miguel Ángel Latre y Rafael Tolosana
 * Modificado por: ¡¡¡PON AQUÍ TU NOMBRE!!!
 * Resumen: Fichero de implementación del módulo principal del programa que 
 *          manipula imágenes BMP en la 5ª práctica.
 * Nota: El código de este programa está repartido en varios módulos.
 *       Para compilarlo, hay que ejecutar el comando
 *           make bmp
  *       o ejecutar la tarea "Compilar «bmp»" de VSC.
 * 
 *       Para ejecutarlo, una vez compilado, hay que ejecutar el comando
 *           bin/bmp
 *       o, en Windows,
 *           bin\bmp.exe
 *       o ejecutar la tarea "Ejecutar «bmp»" de VSC.
 *****************************************************************************/
#include <cctype>
#include <iostream>
#include <string>
#include "imagen-bmp.hpp"
using namespace std;

void Negativizar(Imagen &imagen){
    for(unsigned i = 0; i < imagen.alto; i++){
        for(unsigned j = 0; j < imagen.ancho; j++){
            imagen.pixels[i][j].azul = 255 - imagen.pixels[i][j].azul;
            imagen.pixels[i][j].verde = 255 - imagen.pixels[i][j].verde;
            imagen.pixels[i][j].rojo = 255 - imagen.pixels[i][j].rojo;
        }
    }
}

void Permutar(Imagen &imagen){
    for(unsigned i = 0; i < imagen.ancho; i++){
        for(unsigned j = 0; j < imagen.alto; j++){
            char aux = imagen.pixels[i][j].rojo;
            imagen.pixels[i][j].rojo = imagen.pixels[i][j].verde;
            imagen.pixels[i][j].verde = imagen.pixels[i][j].azul;
            imagen.pixels[i][j].azul = aux;
        }
    }
}

void Rotar(Imagen &imagen){
    for(unsigned i = 0; i < imagen.alto; i++){
        for(unsigned j = 0; j < imagen.ancho/2; j++){
            Pixel aux = imagen.pixels[i][j];
            imagen.pixels[i][j] = imagen.pixels[imagen.ancho -1 - i][imagen.alto -1 -j];
            imagen.pixels[imagen.ancho -1 - i][imagen.alto -1 -j] = aux;
        }
    }
}

void EscribirMenu(Imagen &imagen){
    char opcion;
    cout << "Escriba una opción (N - negativizar; P - permutar; R - rotar): ";
    cin >> opcion;
    
    switch(toupper(opcion)){
        case 'N':
            Negativizar(imagen);
            break;
        case 'P':
            Permutar(imagen);
            break;
        case 'R':
            Rotar(imagen);
            break;
        default:
            cout << "Opcion desconocida" << endl;
    }
}

/* 
 * Programa de ejemplo que lee la imagen «datos/prog1.bmp» y genera la imagen
 * «datos/imagen-generada.bmp». Compílalo y ejecútalo una vez para comprobar
 * que genera la imagen «datos/imagen-generada.bmp» y que esta se puede
 * visualizar en Visual Studio Code.
 * Después modifica la función «main» (incluyendo esta especificación) para
 * resolver el problema solicitado en la tarea 2 de la práctica.
 */
int main() {
    static Imagen img;
    string nombreFichero;
    /* 
     * Deberás completar el código aquí para pedir el nombre del fichero y
     * completar la interacción con el usuario.
     */
    cout << "Escriba el nombre de un fichero BMP: ";
    cin >> nombreFichero;
    bool lecturaCorrecta;
    leerImagen(nombreFichero, img, lecturaCorrecta);
    if (lecturaCorrecta) {
        /*
         * Aquí irá el código que manipule las imágenes según lo solicitado en
         * el enunciado de la práctica. Lo ideal es que haya invocaciones a
         * funciones que realicen esas manipulaciones.
         */
        EscribirMenu(img);
        string nombreFicheroDestino;
        cout << "Escriba el nombre de un fichero BMP: ";
        cin >> nombreFicheroDestino;
        guardarImagen(nombreFicheroDestino, img);
        return 0;
    } else {
        return 1;
    }
}