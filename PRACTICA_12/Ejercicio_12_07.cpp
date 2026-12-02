
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

void calcular();

int main()
{
    calcular();

    return 0;
}

void calcular()
{
    ifstream entrada;
    entrada.open("calificaciones.txt");

    string linea, nombre;
    double nota, suma, promedio;
    int contador;

    if (entrada.is_open())
    {
        ofstream salida;
        salida.open("promedios.txt");

        if (salida.is_open())
        {
            while (getline(entrada, linea))
            {
                stringstream datos(linea);

                datos >> nombre;

                suma = 0;
                contador = 0;

                while (datos >> nota)
                {
                    suma += nota;
                    contador++;
                }

                if (contador > 0)
                {
                    promedio = suma / contador;

                    salida << nombre << " ";
                    salida << promedio << endl;
                }
            }

            salida.close();
            cout << "Promedios guardados";
        }
        else
        {
            cout << "Error al crear archivo";
        }

        entrada.close();
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}