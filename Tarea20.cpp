#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;


struct Producto {
    int codigo;
    char nombre[50];
    float precio;
    int stock;
    bool activo;
};


void menuPrincipal();
void menuProductos();

void registrarProducto();
void listarProductos();
void buscarPorCodigo();
void buscarPorNombre();
void modificarPrecio();
void actualizarStock();
void eliminarProducto();

void procesoVenta();


int main() {
    menuPrincipal();
    return 0;
}


void menuPrincipal() {

    int opcion;

    do {
        cout << "\n============================";
        cout << "\n SISTEMA DE VENTAS";
        cout << "\n============================";
        cout << "\n1. Gestion de productos";
        cout << "\n2. Proceso de venta";
        cout << "\n3. Salir";
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {

            case 1:
                menuProductos();
                break;

            case 2:
                procesoVenta();
                break;

            case 3:
                cout << "\nSaliendo del sistema...\n";
                break;

            default:
                cout << "\nOpcion invalida.\n";
        }

    } while(opcion != 3);
}


void menuProductos() {

    int opcion;

    do {
        cout << "\n============================";
        cout << "\n GESTION DE PRODUCTOS";
        cout << "\n============================";
        cout << "\n1. Registrar producto";
        cout << "\n2. Listar productos";
        cout << "\n3. Buscar por codigo";
        cout << "\n4. Buscar por nombre";
        cout << "\n5. Modificar precio";
        cout << "\n6. Actualizar stock";
        cout << "\n7. Eliminar producto";
        cout << "\n8. Volver";
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {

            case 1:
                registrarProducto();
                break;

            case 2:
                listarProductos();
                break;

            case 3:
                buscarPorCodigo();
                break;

            case 4:
                buscarPorNombre();
                break;

            case 5:
                modificarPrecio();
                break;

            case 6:
                actualizarStock();
                break;

            case 7:
                eliminarProducto();
                break;

            case 8:
                break;

            default:
                cout << "\nOpcion invalida.\n";
        }

    } while(opcion != 8);
}


void registrarProducto() {

    Producto p;

    ofstream archivo("productos.dat", ios::binary | ios::app);

    if(!archivo) {
        cout << "\nError al abrir archivo.\n";
        return;
    }

    cout << "\nCodigo: ";
    cin >> p.codigo;

    cin.ignore();

    cout << "Nombre: ";
    cin.getline(p.nombre, 50);

    cout << "Precio: ";
    cin >> p.precio;

    cout << "Stock: ";
    cin >> p.stock;

    p.activo = true;

    archivo.write((char*)&p, sizeof(Producto));

    archivo.close();

    cout << "\nProducto registrado correctamente.\n";
}


void listarProductos() {

    Producto p;

    ifstream archivo("productos.dat", ios::binary);

    if(!archivo) {
        cout << "\nNo existe el archivo.\n";
        return;
    }

    cout << "\n======= PRODUCTOS =======\n";

    while(archivo.read((char*)&p, sizeof(Producto))) {

        if(p.activo) {

            cout << "\nCodigo: " << p.codigo;
            cout << "\nNombre: " << p.nombre;
            cout << "\nPrecio: Q" << p.precio;
            cout << "\nStock: " << p.stock;
            cout << "\n------------------------";
        }
    }

    archivo.close();
}


void buscarPorCodigo() {

    Producto p;
    int codigo;
    bool encontrado = false;

    ifstream archivo("productos.dat", ios::binary);

    if(!archivo) {
        cout << "\nError al abrir archivo.\n";
        return;
    }

    cout << "\nIngrese codigo: ";
    cin >> codigo;

    while(archivo.read((char*)&p, sizeof(Producto))) {

        if(p.codigo == codigo && p.activo) {

            cout << "\nProducto encontrado:";
            cout << "\nNombre: " << p.nombre;
            cout << "\nPrecio: Q" << p.precio;
            cout << "\nStock: " << p.stock;

            encontrado = true;
            break;
        }
    }

    if(!encontrado) {
        cout << "\nProducto no encontrado.\n";
    }

    archivo.close();
}


void buscarPorNombre() {

    Producto p;
    char nombre[50];
    bool encontrado = false;

    ifstream archivo("productos.dat", ios::binary);

    if(!archivo) {
        cout << "\nError al abrir archivo.\n";
        return;
    }

    cin.ignore();

    cout << "\nIngrese nombre: ";
    cin.getline(nombre, 50);

    while(archivo.read((char*)&p, sizeof(Producto))) {

        if(strcmp(p.nombre, nombre) == 0 && p.activo) {

            cout << "\nProducto encontrado:";
            cout << "\nCodigo: " << p.codigo;
            cout << "\nPrecio: Q" << p.precio;
            cout << "\nStock: " << p.stock;

            encontrado = true;
            break;
        }
    }

    if(!encontrado) {
        cout << "\nProducto no encontrado.\n";
    }

    archivo.close();
}


void modificarPrecio() {

    Producto p;
    int codigo;
    bool encontrado = false;

    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);

    if(!archivo) {
        cout << "\nError al abrir archivo.\n";
        return;
    }

    cout << "\nIngrese codigo del producto: ";
    cin >> codigo;

    while(archivo.read((char*)&p, sizeof(Producto))) {

        if(p.codigo == codigo && p.activo) {

            cout << "\nPrecio actual: Q" << p.precio;
            cout << "\nNuevo precio: ";
            cin >> p.precio;

            archivo.seekp(archivo.tellg() - (long)sizeof(Producto));

            archivo.write((char*)&p, sizeof(Producto));

            encontrado = true;

            cout << "\nPrecio actualizado.\n";
            break;
        }
    }

    if(!encontrado) {
        cout << "\nProducto no encontrado.\n";
    }

    archivo.close();
}


void actualizarStock() {

    Producto p;
    int codigo;
    bool encontrado = false;

    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);

    if(!archivo) {
        cout << "\nError al abrir archivo.\n";
        return;
    }

    cout << "\nIngrese codigo del producto: ";
    cin >> codigo;

    while(archivo.read((char*)&p, sizeof(Producto))) {

        if(p.codigo == codigo && p.activo) {

            cout << "\nStock actual: " << p.stock;
            cout << "\nNuevo stock: ";
            cin >> p.stock;

            archivo.seekp(archivo.tellg() - (long)sizeof(Producto));

            archivo.write((char*)&p, sizeof(Producto));

            encontrado = true;

            cout << "\nStock actualizado.\n";
            break;
        }
    }

    if(!encontrado) {
        cout << "\nProducto no encontrado.\n";
    }

    archivo.close();
}


void eliminarProducto() {

    Producto p;
    int codigo;
    bool encontrado = false;

    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);

    if(!archivo) {
        cout << "\nError al abrir archivo.\n";
        return;
    }

    cout << "\nIngrese codigo del producto: ";
    cin >> codigo;

    while(archivo.read((char*)&p, sizeof(Producto))) {

        if(p.codigo == codigo && p.activo) {

            p.activo = false;

            archivo.seekp(archivo.tellg() - (long)sizeof(Producto));

            archivo.write((char*)&p, sizeof(Producto));

            encontrado = true;

            cout << "\nProducto eliminado correctamente.\n";
            break;
        }
    }

    if(!encontrado) {
        cout << "\nProducto no encontrado.\n";
    }

    archivo.close();
}


void procesoVenta() {

    Producto p;

    int codigo;
    int cantidad;

    bool encontrado = false;

    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);

    if(!archivo) {
        cout << "\nError al abrir archivo.\n";
        return;
    }

    cout << "\nIngrese codigo del producto: ";
    cin >> codigo;

    while(archivo.read((char*)&p, sizeof(Producto))) {

        if(p.codigo == codigo && p.activo) {

            encontrado = true;

            cout << "\nProducto: " << p.nombre;
            cout << "\nPrecio: Q" << p.precio;
            cout << "\nStock disponible: " << p.stock;

            cout << "\nCantidad a vender: ";
            cin >> cantidad;

            if(cantidad <= 0) {
                cout << "\nCantidad invalida.\n";
                archivo.close();
                return;
            }

            if(cantidad > p.stock) {
                cout << "\nNo hay suficiente stock.\n";
                archivo.close();
                return;
            }

            float subtotal = p.precio * cantidad;
            float iva = subtotal * 0.12;
            float total = subtotal + iva;

            cout << "\n======= FACTURA =======";
            cout << "\nSubtotal: Q" << subtotal;
            cout << "\nIVA (12%): Q" << iva;
            cout << "\nTOTAL: Q" << total;

           
            p.stock -= cantidad;

            archivo.seekp(archivo.tellg() - (long)sizeof(Producto));

            archivo.write((char*)&p, sizeof(Producto));

            cout << "\n\nVenta realizada correctamente.\n";

            break;
        }
    }

    if(!encontrado) {
        cout << "\nProducto no encontrado.\n";
    }

    archivo.close();
}
