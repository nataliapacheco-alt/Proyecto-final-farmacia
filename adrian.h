
#ifndef ADRIAN_H
#define ADRIAN_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include "estructuras.h"

using namespace std;

void adrian_limpiar();
bool adrian_existeCliente(string ci);
bool adrian_existeProveedor(string codigo);
bool adrian_existeProducto(string codigo);
int adrian_nuevaCompra();
bool adrian_actualizarStock(char codigo[], int cantidad, float precio);
void adrian_registrarCliente();
void adrian_listarClientes();
void adrian_buscarCliente();
void adrian_modificarCliente();
void adrian_eliminarCliente();
void adrian_menuClientes();
void adrian_registrarProveedor();
void adrian_listarProveedores();
void adrian_buscarProveedor();
void adrian_modificarProveedor();
void adrian_eliminarProveedor();
void adrian_menuProveedores();
void adrian_registrarCompra();
void adrian_listarCompras();
void adrian_detalleCompra();
void adrian_buscarCompraPorNumero();
void adrian_listarComprasPorProveedor();
void adrian_listarComprasPorFecha();
void adrian_reporteGeneralCompras();
void adrian_menuCompras();


void adrian_limpiar() {
    cin.ignore();
}

bool adrian_existeCliente(string ci) {
    Cliente c;
    bool existe = false;

    ifstream archivo("CLIENTES.BIN", ios::binary);

    while (archivo.read((char*)&c, sizeof(Cliente)) && existe == false) {
        if (string(c.ci) == ci && c.eliminado == false) {
            existe = true;
        }
    }

    return existe;
}

bool adrian_existeProveedor(string codigo) {
    Proveedor p;
    bool existe = false;

    ifstream archivo("PROVEEDORES.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(Proveedor)) && existe == false) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            existe = true;
        }
    }

    return existe;
}

bool adrian_existeProducto(string codigo) {
    Producto p;
    bool existe = false;

    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(Producto)) && existe == false) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            existe = true;
        }
    }

    return existe;
}

int adrian_nuevaCompra() {
    Compra c;
    int mayor = 0;

    ifstream archivo("COMPRAS.BIN", ios::binary);

    while (archivo.read((char*)&c, sizeof(Compra))) {
        if (c.numeroCompra > mayor) {
            mayor = c.numeroCompra;
        }
    }

    return mayor + 1;
}


void adrian_registrarCliente() {
    Cliente c;

    cout << endl << "--- REGISTRAR CLIENTE ---" << endl;
    cout << "CI: ";
    cin.getline(c.ci, 15);

    if (adrian_existeCliente(c.ci)) {
        cout << "Ya existe un cliente con esa CI." << endl;
    } else {
        cout << "Nombres: ";
        cin.getline(c.nombres, 40);
        cout << "Apellidos: ";
        cin.getline(c.apellidos, 40);
        cout << "Telefono: ";
        cin.getline(c.telefono, 20);
        cout << "Direccion: ";
        cin.getline(c.direccion, 80);

        c.eliminado = false;

        ofstream archivo("CLIENTES.BIN", ios::binary | ios::app);

        if (archivo) {
            archivo.write((char*)&c, sizeof(Cliente));
            cout << "Cliente registrado." << endl;
        } else {
            cout << "Error al abrir CLIENTES.BIN." << endl;
        }
    }
}

void adrian_listarClientes() {
    Cliente c;
    bool encontrado = false;

    ifstream archivo("CLIENTES.BIN", ios::binary);

    cout << endl << "--- CLIENTES REGISTRADOS ---" << endl;

    while (archivo.read((char*)&c, sizeof(Cliente))) {
        if (c.eliminado == false) {
            encontrado = true;
            cout << endl << "CI: " << c.ci;
            cout << endl << "Nombre: " << c.nombres << " " << c.apellidos;
            cout << endl << "Telefono: " << c.telefono;
            cout << endl << "Direccion: " << c.direccion << endl;
        }
    }

    if (encontrado == false) {
        cout << "No hay clientes registrados." << endl;
    }
}

void adrian_buscarCliente() {
    Cliente c;
    string ci;
    bool encontrado = false;

    cout << "Ingrese la CI: ";
    getline(cin, ci);

    ifstream archivo("CLIENTES.BIN", ios::binary);

    while (archivo.read((char*)&c, sizeof(Cliente))) {
        if (string(c.ci) == ci && c.eliminado == false) {
            encontrado = true;
            cout << endl << "CI: " << c.ci;
            cout << endl << "Nombre: " << c.nombres << " " << c.apellidos;
            cout << endl << "Telefono: " << c.telefono;
            cout << endl << "Direccion: " << c.direccion << endl;
        }
    }

    if (encontrado == false) {
        cout << "Cliente no encontrado." << endl;
    }
}

void adrian_modificarCliente() {
    Cliente c;
    string ci;
    bool encontrado = false;

    cout << "CI del cliente que desea modificar: ";
    getline(cin, ci);

    fstream archivo("CLIENTES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&c, sizeof(Cliente)) && encontrado == false) {
        if (string(c.ci) == ci && c.eliminado == false) {
            encontrado = true;

            cout << "Nuevos nombres: ";
            cin.getline(c.nombres, 40);
            cout << "Nuevos apellidos: ";
            cin.getline(c.apellidos, 40);
            cout << "Nuevo telefono: ";
            cin.getline(c.telefono, 20);
            cout << "Nueva direccion: ";
            cin.getline(c.direccion, 80);

            archivo.seekp(-sizeof(Cliente), ios::cur);
            archivo.write((char*)&c, sizeof(Cliente));

            cout << "Cliente modificado." << endl;
        }
    }

    if (encontrado == false) {
        cout << "Cliente no encontrado." << endl;
    }
}

void adrian_eliminarCliente() {
    Cliente c;
    string ci;
    bool encontrado = false;

    cout << "CI del cliente que desea eliminar: ";
    getline(cin, ci);

    fstream archivo("CLIENTES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&c, sizeof(Cliente)) && encontrado == false) {
        if (string(c.ci) == ci && c.eliminado == false) {
            encontrado = true;
            c.eliminado = true;

            archivo.seekp(-sizeof(Cliente), ios::cur);
            archivo.write((char*)&c, sizeof(Cliente));

            cout << "Cliente eliminado." << endl;
        }
    }

    if (encontrado == false) {
        cout << "Cliente no encontrado." << endl;
    }
}

void adrian_menuClientes() {
    int opcion;

    do {
        cout << endl << "===== GESTION DE CLIENTES =====" << endl;
        cout << "1. Registrar" << endl;
        cout << "2. Listar" << endl;
        cout << "3. Buscar por CI" << endl;
        cout << "4. Modificar" << endl;
        cout << "5. Eliminar" << endl;
        cout << "0. Volver" << endl;
        cout << "Opcion: ";

        cin >> opcion;
        adrian_limpiar();

        switch (opcion) {
            case 1: adrian_registrarCliente(); break;
            case 2: adrian_listarClientes(); break;
            case 3: adrian_buscarCliente(); break;
            case 4: adrian_modificarCliente(); break;
            case 5: adrian_eliminarCliente(); break;
            case 0: break;
            default: cout << "Opcion incorrecta." << endl;
        }

    } while (opcion != 0);
}


void adrian_registrarProveedor() {
    Proveedor p;

    cout << endl << "--- REGISTRAR PROVEEDOR ---" << endl;
    cout << "Codigo: ";
    cin.getline(p.codigo, 15);

    if (adrian_existeProveedor(p.codigo)) {
        cout << "Ya existe ese proveedor." << endl;
    } else {
        cout << "Nombre o razon social: ";
        cin.getline(p.nombre, 60);
        cout << "Telefono: ";
        cin.getline(p.telefono, 20);
        cout << "Direccion: ";
        cin.getline(p.direccion, 80);

        p.eliminado = false;

        ofstream archivo("PROVEEDORES.BIN", ios::binary | ios::app);

        if (archivo) {
            archivo.write((char*)&p, sizeof(Proveedor));
            cout << "Proveedor registrado." << endl;
        } else {
            cout << "Error al abrir PROVEEDORES.BIN." << endl;
        }
    }
}

void adrian_listarProveedores() {
    Proveedor p;
    bool encontrado = false;

    ifstream archivo("PROVEEDORES.BIN", ios::binary);

    cout << endl << "--- PROVEEDORES REGISTRADOS ---" << endl;

    while (archivo.read((char*)&p, sizeof(Proveedor))) {
        if (p.eliminado == false) {
            encontrado = true;
            cout << endl << "Codigo: " << p.codigo;
            cout << endl << "Nombre: " << p.nombre;
            cout << endl << "Telefono: " << p.telefono;
            cout << endl << "Direccion: " << p.direccion << endl;
        }
    }

    if (encontrado == false) {
        cout << "No hay proveedores registrados." << endl;
    }
}

void adrian_buscarProveedor() {
    Proveedor p;
    string codigo;
    bool encontrado = false;

    cout << "Codigo del proveedor: ";
    getline(cin, codigo);

    ifstream archivo("PROVEEDORES.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(Proveedor))) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            encontrado = true;
            cout << endl << "Codigo: " << p.codigo;
            cout << endl << "Nombre: " << p.nombre;
            cout << endl << "Telefono: " << p.telefono;
            cout << endl << "Direccion: " << p.direccion << endl;
        }
    }

    if (encontrado == false) {
        cout << "Proveedor no encontrado." << endl;
    }
}

void adrian_modificarProveedor() {
    Proveedor p;
    string codigo;
    bool encontrado = false;

    cout << "Codigo del proveedor que desea modificar: ";
    getline(cin, codigo);

    fstream archivo("PROVEEDORES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&p, sizeof(Proveedor)) && encontrado == false) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            encontrado = true;

            cout << "Nuevo nombre: ";
            cin.getline(p.nombre, 60);
            cout << "Nuevo telefono: ";
            cin.getline(p.telefono, 20);
            cout << "Nueva direccion: ";
            cin.getline(p.direccion, 80);

            archivo.seekp(-sizeof(Proveedor), ios::cur);
            archivo.write((char*)&p, sizeof(Proveedor));

            cout << "Proveedor modificado." << endl;
        }
    }

    if (encontrado == false) {
        cout << "Proveedor no encontrado." << endl;
    }
}

void adrian_eliminarProveedor() {
    Proveedor p;
    string codigo;
    bool encontrado = false;

    cout << "Codigo del proveedor que desea eliminar: ";
    getline(cin, codigo);

    fstream archivo("PROVEEDORES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&p, sizeof(Proveedor)) && encontrado == false) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            encontrado = true;
            p.eliminado = true;

            archivo.seekp(-sizeof(Proveedor), ios::cur);
            archivo.write((char*)&p, sizeof(Proveedor));

            cout << "Proveedor eliminado." << endl;
        }
    }

    if (encontrado == false) {
        cout << "Proveedor no encontrado." << endl;
    }
}

void adrian_menuProveedores() {
    int opcion;

    do {
        cout << endl << "===== GESTION DE PROVEEDORES =====" << endl;
        cout << "1. Registrar" << endl;
        cout << "2. Listar" << endl;
        cout << "3. Buscar por codigo" << endl;
        cout << "4. Modificar" << endl;
        cout << "5. Eliminar" << endl;
        cout << "0. Volver" << endl;
        cout << "Opcion: ";

        cin >> opcion;
        adrian_limpiar();

        switch (opcion) {
            case 1: adrian_registrarProveedor(); break;
            case 2: adrian_listarProveedores(); break;
            case 3: adrian_buscarProveedor(); break;
            case 4: adrian_modificarProveedor(); break;
            case 5: adrian_eliminarProveedor(); break;
            case 0: break;
            default: cout << "Opcion incorrecta." << endl;
        }

    } while (opcion != 0);
}


bool adrian_actualizarStock(char codigo[], int cantidad, float precio) {
    Producto p;
    bool actualizado = false;

    fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);

    if (archivo) {
        while (archivo.read((char*)&p, sizeof(Producto)) && actualizado == false) {
            if (string(p.codigo) == codigo && p.eliminado == false) {
                p.cantidad = p.cantidad + cantidad;
                p.precioCompra = precio;

                archivo.seekp(-sizeof(Producto), ios::cur);
                archivo.write((char*)&p, sizeof(Producto));

                actualizado = true;
            }
        }
    }

    return actualizado;
}


void adrian_registrarCompra() {
    Compra c;
    DetalleCompra detalles[50];
    int cantidadDetalles = 0;
    char respuesta;

    cout << endl << "--- REGISTRAR COMPRA ---" << endl;
    cout << "Codigo del proveedor: ";
    cin.getline(c.codigoProveedor, 15);

    if (adrian_existeProveedor(c.codigoProveedor) == false) {
        cout << "El proveedor no existe." << endl;
    } else {
        c.numeroCompra = adrian_nuevaCompra();

        cout << "Fecha de compra (DD/MM/AAAA): ";
        cin.getline(c.fechaCompra, 15);

        c.total = 0;

        do {
            cout << endl << "Codigo del producto: ";
            cin.getline(detalles[cantidadDetalles].codigoProducto, 15);

            if (adrian_existeProducto(detalles[cantidadDetalles].codigoProducto) == false) {
                cout << "El producto no existe." << endl;
            } else {
                cout << "Cantidad comprada: ";
                cin >> detalles[cantidadDetalles].cantidadComprada;

                cout << "Precio de compra unitario: ";
                cin >> detalles[cantidadDetalles].precioCompraUnitario;

                adrian_limpiar();

                if (detalles[cantidadDetalles].cantidadComprada > 0 && detalles[cantidadDetalles].precioCompraUnitario >= 0) {

                    detalles[cantidadDetalles].numeroCompra = c.numeroCompra;

                    detalles[cantidadDetalles].subtotal =detalles[cantidadDetalles].cantidadComprada *detalles[cantidadDetalles].precioCompraUnitario;

                    c.total = c.total + detalles[cantidadDetalles].subtotal;

                    cantidadDetalles++;

                    cout << "Producto agregado." << endl;
                } else {
                    cout << "Cantidad o precio incorrecto." << endl;
                }
            }

            if (cantidadDetalles < 50) {
                cout << "Desea agregar otro producto? (S/N): ";
                cin >> respuesta;
                adrian_limpiar();
            } else {
                cout << "Se alcanzo el limite de 50 productos por compra." << endl;
                respuesta = 'N';
            }

        } while ((respuesta == 'S' || respuesta == 's') && cantidadDetalles < 50);

        if (cantidadDetalles == 0) {
            cout << "No se registro la compra porque no tiene productos." << endl;
        } else {
            ofstream archivoCompra("COMPRAS.BIN", ios::binary | ios::app);
            ofstream archivoDetalle("DETALLECOMPRA.BIN", ios::binary | ios::app);

            if (!archivoCompra || !archivoDetalle) {
                cout << "Error al abrir los archivos de compras." << endl;
            } else {
                archivoCompra.write((char*)&c, sizeof(Compra));

                for (int i = 0; i < cantidadDetalles; i++) {
                    archivoDetalle.write((char*)&detalles[i], sizeof(DetalleCompra));
                }

                archivoCompra.close();
                archivoDetalle.close();

                bool inventarioActualizado = true;

                for (int i = 0; i < cantidadDetalles; i++) {
                    if (adrian_actualizarStock(detalles[i].codigoProducto,detalles[i].cantidadComprada,detalles[i].precioCompraUnitario) == false) {

                        inventarioActualizado = false;
                    }
                }

                if (inventarioActualizado == false) {
                    cout << "Error al actualizar el inventario." << endl;
                } else {
                    cout << endl << "Compra registrada correctamente." << endl;
                    cout << "Numero de compra: " << c.numeroCompra << endl;
                    cout << "Total: Bs " << c.total << endl;
                }
            }
        }
    }
}


void adrian_listarCompras() {
    Compra c;
    Proveedor p;
    bool encontrado = false;

    ifstream archivo("COMPRAS.BIN", ios::binary);

    cout << endl << "--- COMPRAS REGISTRADAS ---" << endl;

    while (archivo.read((char*)&c, sizeof(Compra))) {
        encontrado = true;

        cout << endl << "Numero de compra: " << c.numeroCompra;
        cout << endl << "Codigo del proveedor: " << c.codigoProveedor;

        ifstream archivoProveedor("PROVEEDORES.BIN", ios::binary);
        bool proveedorEncontrado = false;

        while (archivoProveedor.read((char*)&p, sizeof(Proveedor)) && proveedorEncontrado == false) {
            if (string(p.codigo) == c.codigoProveedor) {
                cout << endl << "Proveedor: " << p.nombre;
                proveedorEncontrado = true;
            }
        }

        cout << endl << "Fecha: " << c.fechaCompra;
        cout << endl << "Total: Bs " << c.total << endl;
    }

    if (encontrado == false) {
        cout << "No hay compras registradas." << endl;
    }
}


void adrian_detalleCompra() {
    int numero;
    Compra c;
    DetalleCompra d;
    Producto p;
    bool existe = false;
    bool encontrado = false;

    cout << "Numero de compra: ";
    cin >> numero;
    adrian_limpiar();

    ifstream archivoCompra("COMPRAS.BIN", ios::binary);

    while (archivoCompra.read((char*)&c, sizeof(Compra)) && existe == false) {
        if (c.numeroCompra == numero) {
            existe = true;
        }
    }

    if (existe == false) {
        cout << "Compra no encontrada." << endl;
    } else {
        cout << endl << "--- DETALLE DE LA COMPRA ---" << endl;

        ifstream archivoDetalle("DETALLECOMPRA.BIN", ios::binary);

        while (archivoDetalle.read((char*)&d, sizeof(DetalleCompra))) {
            if (d.numeroCompra == numero) {
                encontrado = true;

                cout << endl << "Codigo del producto: " << d.codigoProducto;

                ifstream archivoProducto("PRODUCTOS.BIN", ios::binary);
                bool productoEncontrado = false;

                while (archivoProducto.read((char*)&p, sizeof(Producto)) && productoEncontrado == false) {
                    if (string(p.codigo) == d.codigoProducto) {
                        cout << endl << "Nombre: " << p.nombre;
                        productoEncontrado = true;
                    }
                }

                cout << endl << "Cantidad: " << d.cantidadComprada;
                cout << endl << "Precio unitario: Bs " << d.precioCompraUnitario;
                cout << endl << "Subtotal: Bs " << d.subtotal << endl;
            }
        }

        if (encontrado == false) {
            cout << "No se encontraron detalles." << endl;
        }
    }
}


void adrian_buscarCompraPorNumero() {
    Compra c;
    int numero;
    bool encontrado = false;

    cout << "Numero de compra: ";
    cin >> numero;
    adrian_limpiar();

    ifstream archivo("COMPRAS.BIN", ios::binary);

    while (archivo.read((char*)&c, sizeof(Compra))) {
        if (c.numeroCompra == numero) {
            encontrado = true;

            cout << endl << "--- COMPRA ENCONTRADA ---" << endl;
            cout << "Numero: " << c.numeroCompra << endl;
            cout << "Codigo proveedor: " << c.codigoProveedor << endl;
            cout << "Fecha: " << c.fechaCompra << endl;
            cout << "Total: Bs " << c.total << endl;
        }
    }

    if (encontrado == false) {
        cout << "Compra no encontrada." << endl;
    }
}


void adrian_listarComprasPorProveedor() {
    Compra c;
    string codigo;
    bool encontrado = false;

    cout << "Codigo del proveedor: ";
    getline(cin, codigo);

    ifstream archivo("COMPRAS.BIN", ios::binary);

    cout << endl << "--- COMPRAS DEL PROVEEDOR ---" << endl;

    while (archivo.read((char*)&c, sizeof(Compra))) {
        if (string(c.codigoProveedor) == codigo) {
            encontrado = true;

            cout << endl << "Numero: " << c.numeroCompra;
            cout << endl << "Fecha: " << c.fechaCompra;
            cout << endl << "Total: Bs " << c.total << endl;
        }
    }

    if (encontrado == false) {
        cout << "No existen compras para ese proveedor." << endl;
    }
}


void adrian_listarComprasPorFecha() {
    Compra c;
    string fecha;
    bool encontrado = false;

    cout << "Fecha (DD/MM/AAAA): ";
    getline(cin, fecha);

    ifstream archivo("COMPRAS.BIN", ios::binary);

    cout << endl << "--- COMPRAS POR FECHA ---" << endl;

    while (archivo.read((char*)&c, sizeof(Compra))) {
        if (string(c.fechaCompra) == fecha) {
            encontrado = true;

            cout << endl << "Numero: " << c.numeroCompra;
            cout << endl << "Proveedor: " << c.codigoProveedor;
            cout << endl << "Total: Bs " << c.total << endl;
        }
    }

    if (encontrado == false) {
        cout << "No existen compras en esa fecha." << endl;
    }
}


void adrian_reporteGeneralCompras() {
    Compra c;
    int cantidadCompras = 0;
    float totalCompras = 0;
    float mayorCompra = 0;

    ifstream archivo("COMPRAS.BIN", ios::binary);

    cout << endl << "--- REPORTE GENERAL DE COMPRAS ---" << endl;

    while (archivo.read((char*)&c, sizeof(Compra))) {
        cantidadCompras++;
        totalCompras = totalCompras + c.total;

        if (c.total > mayorCompra) {
            mayorCompra = c.total;
        }
    }

    cout << "Cantidad de compras: " << cantidadCompras << endl;
    cout << "Total comprado: Bs " << totalCompras << endl;
    cout << "Compra de mayor valor: Bs " << mayorCompra << endl;

    if (cantidadCompras > 0) {
        cout << "Promedio por compra: Bs " << totalCompras / cantidadCompras << endl;
    } else {
        cout << "No hay compras registradas." << endl;
    }
}


void adrian_menuCompras() {
    int opcion;

    do {
        cout << endl << "===== COMPRAS A PROVEEDORES =====" << endl;
        cout << "1. Registrar compra" << endl;
        cout << "2. Listar compras" << endl;
        cout << "3. Consultar detalle de compra" << endl;
        cout << "4. Buscar compra por numero" << endl;
        cout << "5. Listar compras por proveedor" << endl;
        cout << "6. Listar compras por fecha" << endl;
        cout << "7. Reporte general de compras" << endl;
        cout << "0. Volver" << endl;
        cout << "Opcion: ";

        cin >> opcion;
        adrian_limpiar();

        switch (opcion) {
            case 1: adrian_registrarCompra(); break;
            case 2: adrian_listarCompras(); break;
            case 3: adrian_detalleCompra(); break;
            case 4: adrian_buscarCompraPorNumero(); break;
            case 5: adrian_listarComprasPorProveedor(); break;
            case 6: adrian_listarComprasPorFecha(); break;
            case 7: adrian_reporteGeneralCompras(); break;
            case 0: break;
            default: cout << "Opcion incorrecta." << endl;
        }

    } while (opcion != 0);
}

#endif
