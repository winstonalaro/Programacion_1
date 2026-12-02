
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Estudiante
{
    string nombres;
    int notaFinal;
};

void clasificar(vector<Estudiante> estudiantes);

int main()
{
    srand(time(NULL));

    vector<Estudiante> estudiantes;
    Estudiante e;

    string nombres[10] = {"Juan", "Pedro", "Maria",
        "Ana", "Luis", "Carlos", "Sofia",
        "Miguel", "Lucia", "Pablo"};

    int n;

    cout << "Cantidad de estudiantes: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        e.nombres = nombres[rand() % 10];
        e.notaFinal = rand() % 101;

        estudiantes.push_back(e);
    }

    clasificar(estudiantes);

    return 0;
}

void clasificar(vector<Estudiante> estudiantes)
{
    cout << "\nAPROBADOS:" << endl;

    for (int i = 0; i < estudiantes.size(); i++)
    {
        if (estudiantes[i].notaFinal >= 60)
        {
            cout << estudiantes[i].nombres << " ";
            cout << estudiantes[i].notaFinal << endl;
        }
    }

    cout << "\nREPROBADOS:" << endl;

    for (int i = 0; i < estudiantes.size(); i++)
    {
        if (estudiantes[i].notaFinal < 60)
        {
            cout << estudiantes[i].nombres << " ";
            cout << estudiantes[i].notaFinal << endl;
        }
    }
}