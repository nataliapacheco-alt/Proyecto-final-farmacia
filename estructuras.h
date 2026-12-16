#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

struct Producto {
    char codigo[15];
    char nombre[50];
    char categoria[30];
    char descripcion[100];
    float precioCompra;
    float precioVenta;
    int cantidad;
    char fechaVencimiento[15];
    bool eliminado;
};

struct Cliente {
    char ci[15];
    char nombres[40];
    char apellidos[40];
    char telefono[20];
    char direccion[80];
    bool eliminado;
};

struct Proveedor {
    char codigo[15];
    char nombre[60];
    char telefono[20];
    char direccion[80];
    bool eliminado;
};

struct Compra {
    int numeroCompra;
    char codigoProveedor[15];
    char fechaCompra[15];
    float total;
};

struct DetalleCompra {
    int numeroCompra;
    char codigoProducto[15];
    int cantidadComprada;
    float precioCompraUnitario;
    float subtotal;
};

struct Venta {
    int numeroVenta;
    char ciCliente[15];
    char fechaVenta[15];
    double totalVenta;
    char metodoPago[25];
};

struct DetalleVenta {
    int numeroVenta;
    char codigoProducto[15];
    int cantidadVendida;
    double precioUnitario;
    double subtotal;
};

#endif