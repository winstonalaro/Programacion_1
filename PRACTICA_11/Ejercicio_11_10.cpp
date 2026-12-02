// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Equipo
{
    string nombre;
    int partidosJugados;
    int victorias;
    int puntosTotales;
};

void registrar(vector<Equipo> &equipos, int n);
void simular(vector<Equipo> &equipos);
void ordenar(vector<Equipo> &equipos);
void mostrar(vector<Equipo> equipos);

int main()
{
    srand(time(NULL));

    vector<Equipo> equipos;
    int n, partidos;

    cout << "Cantidad de equipos: ";
    cin >> n;
    cin.ignore();

    if (n >= 2)
    {
        registrar(equipos, n);

        cout << "Cantidad de partidos: ";
        cin >> partidos;

        for (int i = 0; i < partidos; i++)
        {
            simular(equipos);
        }

        ordenar(equipos);
        mostrar(equipos);
    }
    else
    {
        cout << "Se necesitan al menos dos equipos";
    }

    return 0;
}

void registrar(vector<Equipo> &equipos, int n)
{
    Equipo e;

    for (int i = 0; i < n; i++)
    {
        cout << "Nombre del equipo: ";
        getline(cin, e.nombre);

        e.partidosJugados = 0;
        e.victorias = 0;
        e.puntosTotales = 0;

        equipos.push_back(e);
    }
}

void simular(vector<Equipo> &equipos)
{
    int a, b;

    a = rand() % equipos.size();
    b = rand() % equipos.size();

    while (a == b)
    {
        b = rand() % equipos.size();
    }

    equipos[a].partidosJugados++;
    equipos[b].partidosJugados++;

    if (rand() % 2 == 0)
    {
        equipos[a].victorias++;
        equipos[a].puntosTotales += 3;
    }
    else
    {
        equipos[b].victorias++;
        equipos[b].puntosTotales += 3;
    }
}

void ordenar(vector<Equipo> &equipos)
{
    Equipo aux;

    for (int i = 0; i < equipos.size() - 1; i++)
    {
        for (int j = i + 1; j < equipos.size(); j++)
        {
            if (equipos[i].puntosTotales < equipos[j].puntosTotales)
            {
                aux = equipos[i];
                equipos[i] = equipos[j];
                equipos[j] = aux;
            }
        }
    }
}

void mostrar(vector<Equipo> equipos)
{
    cout << "Posicion | Equipo | Jugados | Victorias | Puntos" << endl;

    for (int i = 0; i < equipos.size(); i++)
    {
        cout << i + 1 << " | ";
        cout << equipos[i].nombre << " | ";
        cout << equipos[i].partidosJugados << " | ";
        cout << equipos[i].victorias << " | ";
        cout << equipos[i].puntosTotales << endl;
    }
}