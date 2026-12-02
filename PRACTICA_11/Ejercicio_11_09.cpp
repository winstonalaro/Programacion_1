
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Tarea
{
    string descripcion;
    bool completada;
};

void mostrar(vector<Tarea> tareas);
void completar(vector<Tarea> &tareas, int indice);

int main()
{
    vector<Tarea> tareas;
    Tarea t;
    int n, opcion, indice;

    cout << "Cantidad de tareas: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        cout << "Ingrese descripcion: ";
        getline(cin, t.descripcion);

        t.completada = false;

        tareas.push_back(t);
    }

    do
    {
        cout << "\nMENU DE OPCIONES" << endl;
        cout << "1. Mostrar tareas pendientes" << endl;
        cout << "2. Completar tarea" << endl;
        cout << "3. Salir" << endl;
        cin >> opcion;

        if (opcion == 1)
        {
            mostrar(tareas);
        }
        else if (opcion == 2)
        {
            cout << "Ingrese indice de la tarea: ";
            cin >> indice;

            completar(tareas, indice);
        }

    } while (opcion != 3);

    return 0;
}

void mostrar(vector<Tarea> tareas)
{
    for (int i = 0; i < tareas.size(); i++)
    {
        if (tareas[i].completada == false)
        {
            cout << i << ". ";
            cout << tareas[i].descripcion << endl;
        }
    }
}

void completar(vector<Tarea> &tareas, int indice)
{
    if (indice >= 0 && indice < tareas.size())
    {
        tareas[indice].completada = true;
        cout << "Tarea completada" << endl;
    }
    else
    {
        cout << "Indice incorrecto" << endl;
    }
}