
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
#include <cstring>
using namespace std;

struct Paquete
{
    string codigoRastreo;
    char direccion[50];
    double pesoKg;
    char estado[20];
};
void Recibepaquete(Paquete &j);
int main (){
    Paquete j;
    cout<<"\tDATOS DEL PAQUETE: \n";
    cout<<"Ingrese lo datos del codigo de rastreo: ";
    getline(cin,j.codigoRastreo);
    cout<<"Ingrese la direccion: ";
    cin.getline(j.direccion,50);
    cout<<"ingrese el peso en Kg: ";
    cin>>j.pesoKg;
    strcpy(j.estado,"En transito: ");
    Recibepaquete(j);

    return 0; 
}
void Recibepaquete(Paquete &j){
    cout<<"Recibo de paquete:"<<endl;
    strcpy(j.estado,"Entregado ");
    cout<<"Codigo de rastreo : "<<j.codigoRastreo;
    cout<<"Direccion : "<<j.direccion;
    cout<<"Peso: "<<j.pesoKg;

    cout << "Bytes: " << sizeof(Paquete) << endl;
}