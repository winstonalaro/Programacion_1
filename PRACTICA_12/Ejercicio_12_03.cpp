// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Estudiante
{
    string nombre;
    int edad;
    double promedio;
};

void guardar(int n);
void leer();

int main()
{
    int n;
    cout << "Cantidad de estudiantes: ";
    cin >> n;
    cin.ignore();

    guardar(n);
    leer();

    return 0;
}

void guardar(int n)
{
    ofstream salida;
    salida.open("estudiantes.txt");
    Estudiante e;

    if (salida.is_open())
    {
        for (int i = 0; i < n; i++)
        {
            cout << "Nombre: ";
            getline(cin, e.nombre);

            cout << "Edad: ";
            cin >> e.edad;

            cout << "Promedio: ";
            cin >> e.promedio;
            cin.ignore();

            salida << e.nombre << endl;
            salida << e.edad << " " << e.promedio << endl;
        }

        salida.close();
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}

void leer()
{
    ifstream entrada;
    entrada.open("estudiantes.txt");
    Estudiante e;

    if (entrada.is_open())
    {
        while (getline(entrada, e.nombre) &&
               entrada >> e.edad >> e.promedio)
        {
            entrada.ignore();

            cout << "Nombre: " << e.nombre << endl;
            cout << "Edad: " << e.edad << endl;
            cout << "Promedio: " << e.promedio << endl;
            cout << endl;
        }

        entrada.close();
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}