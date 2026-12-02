// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <iomanip>
using namespace std;

struct Estudiante
{
    char ci[10];
    char nombres[30];
    char apellidos[30];
    char materia[40];
    int paralelo;
};

struct Nota
{
    char ci[10];
    char materia[40];
    int paralelo;
    double nota;
    double porcentaje;
};

void adicionar();
void listar();
void eliminar();
void ingresarNota();

bool existe(char ci[], char materia[], int paralelo);
double calcular(Estudiante e, bool &habilitado);

int main()
{
    int op;

    do
    {
        cout << "\nMENU NOTAS UCB";
        cout << "\n1. Adicionar estudiante";
        cout << "\n2. Listado de habilitados";
        cout << "\n3. Eliminar estudiante";
        cout << "\n4. Adicionar notas";
        cout << "\n5. Salir";
        cout << "\nOpcion: ";
        cin >> op;
        cin.ignore();

        switch (op)
        {
            case 1: adicionar(); break;
            case 2: listar(); break;
            case 3: eliminar(); break;
            case 4: ingresarNota(); break;
        }

    } while (op != 5);

    return 0;
}

bool existe(char ci[], char materia[], int paralelo)
{
    ifstream entrada("ESTUDIANTES.BIN", ios::binary);

    Estudiante e;
    bool encontrado = false;

    while (entrada.read((char*)&e, sizeof(e)))
    {
        if (strcmp(e.ci, ci) == 0 &&
            strcmp(e.materia, materia) == 0 &&
            e.paralelo == paralelo)
        {
            encontrado = true;
        }
    }

    entrada.close();
    return encontrado;
}

void adicionar()
{
    Estudiante e;

    cout << "CI: ";
    cin.getline(e.ci, 10);

    cout << "Nombres: ";
    cin.getline(e.nombres, 30);

    cout << "Apellidos: ";
    cin.getline(e.apellidos, 30);

    cout << "Materia: ";
    cin.getline(e.materia, 40);

    cout << "Paralelo: ";
    cin >> e.paralelo;

    if (existe(e.ci, e.materia, e.paralelo))
    {
        cout << "El registro ya existe";
        return;
    }

    ofstream salida("ESTUDIANTES.BIN",
                    ios::binary | ios::app);

    if (salida.is_open())
    {
        salida.write((char*)&e, sizeof(e));
        salida.close();
        cout << "Estudiante registrado";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}

void ingresarNota()
{
    Nota n;

    cout << "CI: ";
    cin.getline(n.ci, 10);

    cout << "Materia: ";
    cin.getline(n.materia, 40);

    cout << "Paralelo: ";
    cin >> n.paralelo;

    if (!existe(n.ci, n.materia, n.paralelo))
    {
        cout << "Estudiante no registrado";
        return;
    }

    cout << "Nota: ";
    cin >> n.nota;

    cout << "Porcentaje: ";
    cin >> n.porcentaje;

    if (n.nota < 0 || n.nota > 100 ||
        n.porcentaje <= 0 || n.porcentaje > 100)
    {
        cout << "Datos incorrectos";
        return;
    }

    ofstream salida("NOTAS.BIN",
                    ios::binary | ios::app);

    if (salida.is_open())
    {
        salida.write((char*)&n, sizeof(n));
        salida.close();
        cout << "Nota registrada";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}

double calcular(Estudiante e, bool &habilitado)
{
    ifstream entrada("NOTAS.BIN", ios::binary);

    Nota n;
    double promedio = 0;
    int contador = 0;

    habilitado = true;

    while (entrada.read((char*)&n, sizeof(n)))
    {
        if (strcmp(e.ci, n.ci) == 0 &&
            strcmp(e.materia, n.materia) == 0 &&
            e.paralelo == n.paralelo)
        {
            promedio += n.nota * n.porcentaje / 100;

            if (n.nota < 60)
            {
                habilitado = false;
            }

            contador++;
        }
    }

    if (contador == 0)
    {
        habilitado = false;
    }

    entrada.close();
    return promedio;
}

void listar()
{
    ifstream entrada("ESTUDIANTES.BIN", ios::binary);

    Estudiante e;
    bool habilitado;
    double nota, suma = 0;
    int contador = 0;

    cout << fixed << setprecision(1);
    cout << left;

    cout << setw(12) << "CI";
    cout << setw(15) << "Nombres";
    cout << setw(15) << "Apellidos";
    cout << setw(22) << "Materia";
    cout << setw(10) << "Paralelo";
    cout << setw(10) << "Nota";
    cout << "Estado" << endl;

    while (entrada.read((char*)&e, sizeof(e)))
    {
        nota = calcular(e, habilitado);

        cout << setw(12) << e.ci;
        cout << setw(15) << e.nombres;
        cout << setw(15) << e.apellidos;
        cout << setw(22) << e.materia;
        cout << setw(10) << e.paralelo;
        cout << setw(10) << nota;

        if (habilitado)
            cout << "HABILITADO" << endl;
        else
            cout << "NO HABILITADO" << endl;

        suma += nota;
        contador++;
    }

    entrada.close();

    if (contador > 0)
    {
        cout << "\nPromedio general: ";
        cout << suma / contador << endl;
    }
}

void eliminar()
{
    char ci[10];

    cout << "CI del estudiante a eliminar: ";
    cin.getline(ci, 10);

    ifstream entrada("ESTUDIANTES.BIN", ios::binary);

    if (!entrada.is_open())
    {
        cout << "No existe el archivo";
        return;
    }

    ofstream salida("Temporal.bin", ios::binary);

    if (!salida.is_open())
    {
        cout << "Error al crear temporal";
        return;
    }

    Estudiante e;
    bool encontrado = false;

    while (entrada.read((char*)&e, sizeof(e)))
    {
        if (strcmp(e.ci, ci) != 0)
        {
            salida.write((char*)&e, sizeof(e));
        }
        else
        {
            encontrado = true;
        }
    }

    entrada.close();
    salida.close();

    if (encontrado)
    {
        remove("ESTUDIANTES.BIN");
        rename("Temporal.bin", "ESTUDIANTES.BIN");

        ifstream notas("NOTAS.BIN", ios::binary);

        if (notas.is_open())
        {
            ofstream temp("TempNotas.bin", ios::binary);
            Nota n;

            if (temp.is_open())
            {
                while (notas.read((char*)&n, sizeof(n)))
                {
                    if (strcmp(n.ci, ci) != 0)
                    {
                        temp.write((char*)&n, sizeof(n));
                    }
                }

                notas.close();
                temp.close();

                remove("NOTAS.BIN");
                rename("TempNotas.bin", "NOTAS.BIN");
            }
        }

        cout << "Estudiante eliminado";
    }
    else
    {
        remove("Temporal.bin");
        cout << "Estudiante no encontrado";
    }
}