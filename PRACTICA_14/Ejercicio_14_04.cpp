// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
using namespace std;

int mcd(int a, int b);

int main()
{
    int a, b;

    cout << "Ingrese primer numero: ";
    cin >> a;

    cout << "Ingrese segundo numero: ";
    cin >> b;

    cout << "MCD: " << mcd(a, b);

    return 0;
}

int mcd(int a, int b)
{
    if (b == 0)
    {
        if (a < 0)
            return -a;

        return a;
    }

    return mcd(b, a % b);
}