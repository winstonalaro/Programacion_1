

// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
using namespace std; 

struct cuenta
{
    string titular ; 
    int numerodecuenta;
    double saldo;
};

void retirar(cuenta &j);
void deposit(cuenta &j);
int main(){

    cuenta j;
    int n; 
    
    cout<<"ingrese el nombre del titular: ";
    getline(cin,j.titular);
    cout<<"ingrese su numero de cuenta: ";
    cin>>j.numerodecuenta;
    cout<<"ingrese su saldo actual: ";
    cin>>j.saldo;

    cout<<"\tMenu de opciones: "<<endl;
    cout<<"1. Retirar dinero : "<<endl;
    cout<<"2. Depositar dinero : "<<endl; 
    cin>>n;
    if (n == 1)
    {
        retirar(j);
    }
    else if(n == 2){
        deposit(j);
    }
    else{
        cout<<"Error , marque solo 1 - 2 . ";
    }

    return 0;
}
void retirar(cuenta &j){

    double retiro;
    cout<<"Cuanto desea retirar:  ";
    cin>>retiro;
    if (retiro < j.saldo)
    {
        j.saldo -= retiro;
        cout<<"Retiro con exito al numero de cuenta "<<j.numerodecuenta<<endl;
        cout<< "Saldo actual :  "<<j.saldo;
    }
    else{
        cout<<"Saldo insuficiente !  "<<j.saldo;
    }
}
void deposit(cuenta &j){

    double d;
    cout<<"Cuanto desea depositar:  ";
    cin>>d;
    j.saldo += d;
    cout<<"Deposito exitoso , su saldo actual es de  "<<j.saldo;
    cout<<"Su numero de cuenta es : "<<j.numerodecuenta; 
}
