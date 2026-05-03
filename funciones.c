#include <stdio.h>
#include <string.h>
#include "funciones.h"

int menu(){
    int opc;
    printf("\nSeleccione una opcion\n");
    printf("1. Registrar producto\n");
    printf("2. Ver inventario\n");
    printf("3. Producto mas caro y mas barato\n");
    printf("4. Buscar producto\n");
    printf(">> ");
    scanf("%d", &opc);
    getchar(); // limpiar buffer
    return opc;
}

int registrarProducto(char nombres[10][20], float precio[10], int stock[10], int cont){
    printf("Ingrese el nombre del producto %d: ", cont + 1);
    leerCadena(nombres[cont],20);

    printf("Ingrese el precio: ");
    precio[cont] = validarFloatConRango(0,10000);

    printf("Ingrese el stock: ");
    stock[cont] = validarEnteroConRango(0,1000);

    return cont + 1;
}

void verInventario(char nombres[10][20], float precio[10], int stock[10], int cont){
    float totalProducto;
    float totalInventario = 0;
    float precioPromedio = 0;

    if (cont == 0){
        printf("No hay productos\n");
        return;
    }

    printf("\n#\tNombre\tStock\tPrecio\tTotal\n");

    for (int i = 0; i < cont; i++){
        totalProducto = stock[i] * precio[i];
        totalInventario += totalProducto;
        precioPromedio += precio[i];

        printf("%d\t%s\t%d\t%.2f\t%.2f\n",
               i + 1, nombres[i], stock[i], precio[i], totalProducto);
    }

    printf("Total inventario: %.2f\n", totalInventario);

    precioPromedio = precioPromedio / cont;
    printf("Precio promedio: %.2f\n", precioPromedio);
}

void extremos(char nombres[10][20], float precio[10], int cont){
    if (cont == 0){
        printf("No hay productos\n");
        return;
    }

    int max = 0, min = 0;

    for (int i = 1; i < cont; i++){
        if (precio[i] > precio[max]) max = i;
        if (precio[i] < precio[min]) min = i;
    }

    printf("Mas caro: %s (%.2f)\n", nombres[max], precio[max]);
    printf("Mas barato: %s (%.2f)\n", nombres[min], precio[min]);
}

void buscarProducto(char nombres[10][20], float precio[10], int cont){
    char buscado[20];
    int encontrado = 0;

    if (cont == 0){
        printf("No hay productos\n");
        return;
    }

    printf("Ingrese el nombre a buscar: ");
    leerCadena(buscado,20);

    for (int i = 0; i < cont; i++){
        if (strcmp(nombres[i], buscado) == 0){
            printf("Producto: %s - Precio: %.2f\n", nombres[i], precio[i]);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado){
        printf("Producto no encontrado\n");
    }
}

void leerCadena(char cadena[], int n){
    fgets(cadena, n, stdin);

    int len = strlen(cadena);
    if (len > 0 && cadena[len - 1] == '\n'){
        cadena[len - 1] = '\0';
    }
}

int validarEnteroConRango(int a, int b){
    int n;
    int aux;

    do {
        aux = scanf("%d", &n);
        getchar(); // limpiar buffer

        if (aux != 1 || n < a || n > b){
            printf("Valor incorrecto\n>> ");
        }

    } while (aux != 1 || n < a || n > b);

    return n;
}

float validarFloatConRango(int a, int b){
    float n;
    int aux;

    do {
        aux = scanf("%f", &n);
        getchar(); // limpiar buffer

        if (aux != 1 || n < a || n > b){
            printf("Valor incorrecto\n>> ");
        }

    } while (aux != 1 || n < a || n > b);

    return n;
}