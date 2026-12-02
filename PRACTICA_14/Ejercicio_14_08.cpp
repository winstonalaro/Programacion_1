// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
using namespace std;

void ullman(long long n);

int main()
{
    long long n;

    cout << "Ingrese un numero mayor a 1: ";
    cin >> n;

    if (n > 1)
    {
        ullman(n);
    }
    else
    {
        cout << "Numero incorrecto";
    }

    return 0;
}

void ullman(long long n)
{
    cout << n << " ";

    if (n == 1)
    {
        return;
    }

    if (n % 2 == 0)
    {
        ullman(n / 2);
    }
    else
    {
        ullman(n * 3 + 1);
    }
}