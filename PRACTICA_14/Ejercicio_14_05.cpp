// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
#include <vector>
using namespace std;

int sumar(vector<int> &v, int i);

int main()
{
    vector<int> v;
    int n, dato;

    cout << "Cantidad de elementos: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Ingrese numero: ";
        cin >> dato;

        v.push_back(dato);
    }

    cout << "Suma: " << sumar(v, 0);

    return 0;
}

int sumar(vector<int> &v, int i)
{
    if (i == v.size())
    {
        return 0;
    }

    return v[i] + sumar(v, i + 1);
}