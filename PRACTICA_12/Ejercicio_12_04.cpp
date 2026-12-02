
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void buscar(string texto);

int main()
{
    string texto;

    cout << "Ingrese palabra o frase a buscar: ";
    getline(cin, texto);

    buscar(texto);

    return 0;
}

void buscar(string texto)
{
    ifstream entrada;
    entrada.open("datos.txt");

    string linea;
    int contador = 0;
    size_t pos;

    if (texto.empty())
    {
        cout << "Ingrese un texto valido";
        return;
    }

    if (entrada.is_open())
    {
        while (getline(entrada, linea))
        {
            pos = linea.find(texto);

            while (pos != string::npos)
            {
                contador++;
                pos = linea.find(texto, pos + texto.size());
            }
        }

        cout << "Cantidad de coincidencias: " << contador;
        entrada.close();
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}