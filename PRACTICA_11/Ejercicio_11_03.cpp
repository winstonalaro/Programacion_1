
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
using namespace std; 

struct Tiempo
{
    int hora;
    int minuto;
    int segundo; 
};
Tiempo sumar(Tiempo t1,Tiempo t2);
int main (){
    Tiempo t1,t2,resultado; 

    cout<<"ingrese las horas , minutos , segundos: "; 
    cin>>t1.hora>>t1.minuto>>t1.segundo;
    cout<<"ingrese las horas , minutos , segundos: "; 
    cin>>t2.hora>>t2.minuto>>t2.segundo;

    resultado = sumar(t1, t2);
    
    cout << "Resultado: ";
    cout << resultado.hora << ":";
    cout << resultado.minuto << ":";
    cout << resultado.segundo << endl;

    return 0;
}
Tiempo sumar(Tiempo t1,Tiempo t2){
    Tiempo r;
    r.hora = t1.hora + t2.hora;
    r.minuto = t1.minuto + t2.minuto;
    r.segundo = t1.segundo + t2.segundo;

    r.hora += r.minuto / 60;
    r.minuto = r.minuto % 60;

    r.minuto += r.segundo / 60;
    r.segundo = r.segundo % 60;

    return r;
}