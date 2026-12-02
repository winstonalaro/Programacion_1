// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
using namespace std;

int Q(int n);

int main()
{
    int n;

    cout << "Ingrese n: ";
    cin >> n;

    cout << "Resultado: " << Q(n);

    return 0;
}

int Q(int n)
{
    if (n == 0)
    {
        return 0;
    }

    return n * n + Q(n - 1);
}