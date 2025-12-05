#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>
using namespace std;
/*
3. Crea una clase Empresa que tenga una colección de objetos Empleado.
- Cada Empleado tiene un nombre, salario y departamento.
- Implementa métodos para calcular la nómina total, encontrar al empleado con mayor salario y listar a los empleados de un departamento específico.
*/

/*|-class-|__-1-__|-Empleado-|_____|_____| */
class Empleado {
private:
    string nombre;
    int salario;
    string departamento;
public:
    /*|-_-|-Constructor-|-_-|*/
    Empleado() : nombre(""), salario(0), departamento("") {}
    Empleado(string Name, int Salario, string Departamento) : nombre(Name), salario(Salario), departamento(Departamento) {}

    /*|-_-|-Getters-|-_-|*/
    string getNombre() const { return nombre; }
    int getSalario () const { return salario; }
    string getDepartamento() const { return departamento; }

    /*|-_-|-Metodos-|-_-|*/
    void mostrar() const {
        cout<<"Nombre: "<<nombre<<"\n";
        cout<<"Salario: "<<salario<<"\n";
        cout<<"Departamento: "<<departamento<<"\n";
    }
};

/*|-class-|__-2-__|-Empresa-|_____|_____| */
class Empresa {
private:
    vector<Empleado> empresa;
public:
    /*|-_-|-Metodos-|-_-|*/
    void empleado_agregar(string  nombre, int salario, string departamento);
    void empleado_eliminar(string nombre);

    void salario_Nomina() const;
    void salario_Mayor() const;
    void departamento_Buscar(string departamento) const;
};
/*|-class-|__-2-__|-Definicion-|_____|_____|*/
void Empresa::empleado_agregar(string  nombre, int salario, string departamento) { empresa.push_back( {nombre, salario, departamento} ); }
void Empresa::empleado_eliminar(string nombre) {
    for(int i=0; i<empresa.size(); i++)
        if(empresa[i].getNombre() == nombre) {
            empresa.erase(empresa.begin() + i); cout<<"Eliminado correctamente...\n"; return;
        }
    cout<<"Error: empleado no encontrado\n";
}
void Empresa::salario_Nomina() const {
    int total=0;
    for(const auto& empleado : empresa)
        total+=empleado.getSalario();
    cout<<"La nomina total es "<<total<<endl;
}
void Empresa::salario_Mayor() const {
    if(empresa.empty()) { cout << "No hay empleados cargados.\n"; return; }

    int mayor=0;
    for(int i=1; i<empresa.size(); i++)
        if(empresa[mayor].getSalario() < empresa[i].getSalario())
            mayor=i;
    cout<<"El empleado con mayor salario es "<<empresa[mayor].getNombre()<<" con un salario de "<<empresa[mayor].getSalario()<<" en el departamento "<<empresa[mayor].getDepartamento()<<endl;
}
void Empresa::departamento_Buscar(string departamento) const {
    vector<int> indices;
    // Filtro
    for(int i=0; i<empresa.size(); i++)
        if(empresa[i].getDepartamento() == departamento)
            indices.push_back(i);

    // si indices esta vacio:
    if(indices.empty()) { cout<<"Error: empleado no encontrado\n"; return; }

    // Mostrar
    for(int y=0; y<indices.size(); y++) {
        empresa[indices[y]].mostrar();
        cout<<"\n";
    }
}

int main() {
    Empresa empresa;
    int opcion;

    do {
        system("cls"); // Limpia la pantalla

        cout << "===== MENU EMPRESA =====\n";
        cout << "1. Agregar empleado\n";
        cout << "2. Eliminar empleado\n";
        cout << "3. Mostrar nomina total\n";
        cout << "4. Empleado con mayor salario\n";
        cout << "5. Buscar empleados por departamento\n";
        cout << "0. Salir\n";
        cout << "Elige una opcion: ";
        cin >> opcion;

        cin.ignore(); // limpia buffer para getline

        switch (opcion) { // aclaro al crear variables dentro de casos es obligatorio usar llaves
        case 1: {
            string nombre, dept;
            int salario;

            cout << "Nombre del empleado: ";
            getline(cin, nombre);
            cout << "Salario: ";
            cin >> salario;
            cin.ignore();
            cout << "Departamento: ";
            getline(cin, dept);

            empresa.empleado_agregar(nombre, salario, dept);
            cout << "Empleado agregado correctamente.\n";
            break;
        }

        case 2: {
            string nombre;
            cout << "Nombre del empleado a eliminar: ";
            getline(cin, nombre);
            empresa.empleado_eliminar(nombre);
            break;
        }

        case 3:
            empresa.salario_Nomina();
        break;

        case 4:
            empresa.salario_Mayor();
        break;

        case 5: {
            string dept;
            cout << "Departamento a buscar: ";
            getline(cin, dept);
            empresa.departamento_Buscar(dept);
            break;
        }

        case 0:
            cout << "Saliendo...\n";
        break;

        default:
            cout << "Opcion invalida.\n";
        }

        system("pause"); // Pausa antes de limpiar pantalla

    } while (opcion != 0);

    return 0;
}