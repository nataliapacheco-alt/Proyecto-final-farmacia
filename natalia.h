#ifndef NATALIA_H
#define NATALIA_H

#include <fstream>
#include <iostream>
#include <string>
#include <cstring>

using namespace std;

struct Fecha {
    int dia;
    int mes;
    int anio;
};

struct Producto {
    char codigo[5];
    char nombre[30];
    char categoria[6];
    char descripcion[50];
    float precioCompra;
    float precioVenta;
    int cantidadDisponible;
    Fecha fechaVencimiento;
    bool eliminado;
};

void registrarMovimiento(const string& operacion, const string& detalle);
void registrarProducto();
void listarProductos();
void buscarProductoPorCodigo(const string& codigoBuscado);
void buscarProductoPorNombre(const string& nombreBuscado);
void modificarProducto(const string& codigoBuscado);
void eliminarProductoLogico(const string& codigoBuscado);
void eliminarProductoFisico();
void consultarCantidadDisponible(const string& codigoBuscado);
void consultarFechasVencimiento();
void consultarStockBajo(int limiteStock);
void consultarProximosAVencer(int diaAct, int mesAct, int anioAct, int diasVentana);
void menuProductos();

#endif
