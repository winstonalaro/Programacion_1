// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
using namespace std;

struct Jugador
{
    string nickname;
    int nivel;
    int experiencia;
};

void Mostrar(Jugador j);
void AumentarExperiencia(Jugador &j, int puntos);

int main()
{
    Jugador j;
    int puntos;

    cout << "Ingrese nickname: ";
    getline(cin, j.nickname);

    cout << "Ingrese nivel: ";
    cin >> j.nivel;

    cout << "Ingrese experiencia: ";
    cin >> j.experiencia;

    cout << "\nDatos iniciales:" << endl;
    Mostrar(j);

    cout << "\nIngrese puntos de experiencia: ";
    cin >> puntos;

    AumentarExperiencia(j, puntos);

    cout << "\nDatos finales:" << endl;
    Mostrar(j);

    return 0;
}

void Mostrar(Jugador j)
{
    cout << "Nickname: " << j.nickname << endl;
    cout << "Nivel: " << j.nivel << endl;
    cout << "Experiencia: " << j.experiencia << endl;
}

void AumentarExperiencia(Jugador &j, int puntos)
{
    j.experiencia = j.experiencia + puntos;

    if (j.experiencia > 100)
    {
        j.nivel++;
        j.experiencia = 0;
    }
}