//Camilo Andres Castilla Benavides-02222510049___Sebastian Esteban Machado Sanchez-0222510051
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// structs
struct Usuario {
    int id;
    string nombre;
    string correo;
    string contrasena;
    string direccion;
    string metodoPago;
};

struct Producto {
    int id;
    string nombre;
    string descripcion;
    double precio;
    int stock;
};

struct Comentario {
    int id;
    string producto;
    string usuario;
    string comentario;
    string fecha;
};

struct Carrito {
    int idCarrito;
    Usuario usuario;
    vector<Producto> productos;
};

//cosas para usar y que se vea bonito
void linea() {
    cout << "========================================\n";
}

void titulo(string texto) {
    linea();
    cout << "   " << texto << endl;
    linea();
}

void pausa() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore();
    cin.get();
}

string aMayus(string texto) {
    transform(texto.begin(), texto.end(), texto.begin(), ::toupper);
    return texto;
}

// cargar los archivos
void cargarUsuarios(vector<Usuario>& usuarios) {
    ifstream file("Usuarios.txt");
    string linea;

    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        Usuario u;
        string temp;

        getline(ss, temp, ','); u.id = stoi(temp);
        getline(ss, u.nombre, ',');
        getline(ss, u.correo, ',');
        getline(ss, u.contrasena, ',');
        getline(ss, u.direccion, ',');
        getline(ss, u.metodoPago);

        usuarios.push_back(u);
    }
}

void cargarProductos(vector<Producto>& productos) {
    ifstream file("Productos.txt");
    string linea;

    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        Producto p;
        string temp;

        getline(ss, temp, ','); p.id = stoi(temp);
        getline(ss, p.nombre, ',');
        getline(ss, p.descripcion, ',');
        getline(ss, temp, ','); p.precio = stod(temp);
        getline(ss, temp); p.stock = stoi(temp);

        productos.push_back(p);
    }
}

void cargarComentarios(vector<Comentario>& comentarios) {
    ifstream file("Comentarios.txt");
    string linea;

    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        Comentario c;
        string temp;

        getline(ss, temp, ','); c.id = stoi(temp);
        getline(ss, c.producto, ',');
        getline(ss, c.usuario, ',');
        getline(ss, c.comentario, ',');
        getline(ss, c.fecha);

        comentarios.push_back(c);
    }
}

// parte de iniciar sesion
int login(vector<Usuario>& usuarios) {
    string correo, pass;

    titulo("INICIAR SESION");

    cout << "Correo: ";
    cin >> correo;
    cout << "Contrasena: ";
    cin >> pass;

    for (int i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].correo == correo && usuarios[i].contrasena == pass) {
            return i;
        }
    }

    return -1;
}

// cosas que se usan en el menu
void listarProductos(vector<Producto>& productos) {
    for (auto& p : productos) {
        if (p.stock < 15) {
            cout << "[" << p.id << "] "
                 << p.nombre
                 << " | Stock: " << p.stock
                 << " | Precio: $" << p.precio
                 << endl;
        }
    }
}

void comentariosDesdeFecha(vector<Comentario>& comentarios) {
    string fecha;
    cout << "Ingrese fecha (YYYY-MM-DD): ";
    cin >> fecha;

    cout << "\nComentarios:\n";

    for (auto& c : comentarios) {
        if (c.fecha >= fecha) {
            cout << "\nProducto: " << c.producto << endl;
            cout << "Usuario: " << c.usuario << endl;
            cout << "Comentario: " << c.comentario << endl;
            cout << "Fecha: " << c.fecha << endl;
        }
    }
}

void listarUsuarios(vector<Usuario>& usuarios) {
    for (auto& u : usuarios) {
        cout << "[" << u.id << "] "
             << aMayus(u.nombre)
             << " | " << u.correo
             << endl;
    }
}

void agregarAlCarrito(vector<Carrito>& carritos, vector<Producto>& productos, Usuario usuario) {
    int idProd;
    cout << "Ingrese ID del producto: ";
    cin >> idProd;

    for (auto& p : productos) {
        if (p.id == idProd && p.stock > 0) {

            Carrito nuevo;
            nuevo.idCarrito = carritos.size() + 1;
            nuevo.usuario = usuario;
            nuevo.productos.push_back(p);

            carritos.push_back(nuevo);

            p.stock--;

            cout << "Producto agregado correctamente\n";
            return;
        }
    }

    cout << "Producto no disponible o sin stock\n";
}

void listarCarrito(vector<Carrito>& carritos) {
    if (carritos.empty()) {
        cout << "No hay carritos creados.\n";
        return;
    }

    for (auto& c : carritos) {
        linea();
        cout << "Carrito #" << c.idCarrito << endl;
        cout << "Usuario: " << c.usuario.nombre << endl;

        double total = 0;

        for (auto& p : c.productos) {
            cout << "- " << p.nombre << " ($" << p.precio << ")\n";
            total += p.precio;
        }

        cout << "Total: $" << total << endl;
    }
}

// la vida dek codigo
int main() {
    vector<Usuario> usuarios;
    vector<Producto> productos;
    vector<Comentario> comentarios;
    vector<Carrito> carritos;

    cargarUsuarios(usuarios);
    cargarProductos(productos);
    cargarComentarios(comentarios);

    int pos = login(usuarios);

    if (pos == -1) {
        cout << "Usuario invalido\n";
        return 0;
    }

    int opcion;

    do {
        system("cls");

        titulo("SISTEMA DE COMPRAS ONLINE");

        cout << "Usuario: " << usuarios[pos].nombre << "\n\n";

        cout << "[1] Ver productos con bajo stock\n";
        cout << "[2] Ver comentarios por fecha\n";
        cout << "[3] Listar usuarios\n";
        cout << "[4] Agregar producto al carrito\n";
        cout << "[5] Ver carrito\n";
        cout << "[0] Salir\n";

        linea();
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        system("cls");

        switch (opcion) {

            case 1:
                titulo("PRODUCTOS CON STOCK BAJO");
                listarProductos(productos);
                pausa();
                break;

            case 2:
                titulo("COMENTARIOS DESDE FECHA");
                comentariosDesdeFecha(comentarios);
                pausa();
                break;

            case 3:
                titulo("LISTA DE USUARIOS");
                listarUsuarios(usuarios);
                pausa();
                break;

            case 4:
                titulo("AGREGAR PRODUCTO");
                listarProductos(productos);
                agregarAlCarrito(carritos, productos, usuarios[pos]);
                pausa();
                break;

            case 5:
                titulo("CARRITO DE COMPRAS");
                listarCarrito(carritos);
                pausa();
                break;

            case 0:
                cout << "Saliendo del sistema...\n";
                break;

            default:
                cout << "Opcion invalida\n";
                pausa();
        }

    } while (opcion != 0);

    return 0;
}