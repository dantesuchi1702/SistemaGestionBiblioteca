#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define file "libros.dat"
typedef struct
{
    int id; // International Standard Book Number (ISBN)
    char titulo[100];
    int anio;
    char autor[100];
    int cantidad;
} book;
void menu();
FILE *abrir(char *, char *);
book search_file(int, FILE *);
void IngresarLibros(book, FILE *);
void mostrar_libro(book);
void modificarLibro(book, FILE *);
void eliminarLibro(book, FILE *);
int NumMayorA(int);
int main()
{
    FILE *pf;
    book libro;
    bool fin = false;
    int opcion, codigoISBN;
    pf = abrir(file, "r+b"); // invoca a abrir. Si no existe, se crea el archivo binario para almacenar los libros
    while (!fin)
    {
        // esta función se invoca infinitas veces hasta que el usuario decida salir del programa
        menu();
        printf("\n\nElija una opcion: ");
        scanf("%d", &opcion);
        switch (opcion)
        {
        case 1:
            IngresarLibros(libro, pf); // esta funcion solo termina cuando el usuario decida terminar de ingresar libros.
            break;
        case 2:
            rewind(pf);
            printf("\nDATOS DEL O DE LOS LIBROS");
            fread(&libro, sizeof(book), 1, pf);
            while (!feof(pf))
            {
                mostrar_libro(libro); // esta funcion se reutiliza para mostrar a cada libro de la lista de manera individual
                printf("\n");
                fread(&libro, sizeof(book), 1, pf);
            }
            break;
        case 3:
            printf("\nIngrese id del libro (ISBN) - No se pueden repetir libros: ");
            scanf("%d", &codigoISBN);
            libro = search_file(codigoISBN, pf);
            if (libro.id != -1)
            {
                printf("\nDATOS DEL O DE LOS LIBROS");
                mostrar_libro(libro); // esta funcion muestra los datos del libro encontrado
            }
            else
                printf("\nId de libro inexistente. Ingrese otro o seleccione otra opcion que permite el sistema");
            break;
        case 4:
            modificarLibro(libro, pf);
            break;
        case 5:
            eliminarLibro(libro, pf); // esta funcion abre un archivo auxiliar y guardaría todos los libros del original menos el que eligió. El archivo auxi-
            // liar será el nuevo archivo que contiene los libros de la biblioteca. Solo uno a la vez
            // mostramos la lista nueva:
            pf = abrir(file, "r+b");
            fread(&libro, sizeof(book), 1, pf);
            while (!feof(pf))
            {
                mostrar_libro(libro);
                printf("\n");
                fread(&libro, sizeof(book), 1, pf);
            }
            rewind(pf); // por si las dudas
            break;
        case 6:
            // modificamos el fin
            fin = true;
            break;
        }
    }
    fclose(pf);
    return 0;
}
void menu()
{
    printf("\n================================================\n");
    printf("\n");
    printf("\tSISTEMA DE GESTION DE BIBLIOTECA");
    printf("\n");
    printf("\n");
    printf("================================================\n");
    printf("\n");
    printf("1.Agregar libro\n");
    printf("2.Mostrar libros\n");
    printf("3.Buscar libro\n");
    printf("4.Modificar libros\n"); // luego desarrollaremos la funcion que permite pedir prestamos y devoluciones de libros. Esto es una versión beta.
    printf("5.Eliminar libro\n");
    printf("6.Salir");
}
void IngresarLibros(book libro_nuevo, FILE *pf)
{
    int codigoISBN;
    printf("\nIngrese id del libro (no se pueden repetir libros) - Ingrese un 0 para salir: ");
    scanf("%d", &codigoISBN);
    while (codigoISBN != 0)
    {
        libro_nuevo = search_file(codigoISBN, pf);
        if (libro_nuevo.id == -1)
        {
            libro_nuevo.id = codigoISBN;
            printf("\nIngrese titulo del libro: ");
            getchar();
            fgets(libro_nuevo.titulo, sizeof(libro_nuevo.titulo), stdin);
            printf("\nIngrese anio de publicacion: ");
            scanf("%d", &libro_nuevo.anio);
            printf("\nIngrese autor del libro: ");
            getchar();
            fgets(libro_nuevo.autor, sizeof(libro_nuevo.autor), stdin);
            printf("\nIngrese cantidad de ejemplares: ");
            libro_nuevo.cantidad = NumMayorA(0);
            fwrite(&libro_nuevo, sizeof(book), 1, pf);
        }
        else
            printf("\nEl id ingresado ya existe. Ingrese otro id o seleccione otra opcion que permite el sistema");
        printf("\nIngrese id del libro (no se pueden repetir libros) - Ingrese un 0 para salir: ");
        scanf("%d", &codigoISBN);
    }
}
int NumMayorA(int lim)
{
    int num;
    bool flag = false;
    do
    {
        if (flag)
            printf("\nIngrese un numero mayor a %d: ", lim);
        scanf("%d", &num);
        flag = true;
    } while (num < lim);
    return num;
}
book search_file(int codBuscado, FILE *archivo)
{
    book libro;
    bool encontrado = false;
    rewind(archivo);
    fread(&libro, sizeof(book), 1, archivo);
    while (!feof(archivo) && !encontrado)
    {
        if (libro.id == codBuscado)
            encontrado = true;
        else
            fread(&libro, sizeof(book), 1, archivo);
    }
    if (!encontrado)
        libro.id = -1;
    return libro;
}
void mostrar_libro(book libro)
{
    printf("\nId: %d", libro.id);
    printf("\nTitulo: %s", libro.titulo);
    printf("\nAnio de publicacion: %d", libro.anio);
    printf("\nAutor: %s", libro.autor);
    printf("\nCantidad de ejemplares: %d", libro.cantidad);
}
FILE *abrir(char *apertura, char *modo)
{
    FILE *fp;
    fp = fopen(apertura, modo);
    if (fp == NULL)
    {
        printf("\nEl archivo %s no se pudo abrir. Se crea uno nuevo.", apertura);
        fp = fopen(apertura, "w+b");
        if (fp == NULL)
        {
            printf("\nEl archivo %s no se pudo abrir.", apertura);
            exit(1);
        }
    }
    return fp;
}
void modificarLibro(book libroNuevo, FILE *pf)
{
    int codigoISBN, opcion;
    printf("\nIngrese el codigo de libro que desee modificar: ");
    scanf("%d", &codigoISBN);
    do
    {
        libroNuevo = search_file(codigoISBN, pf);
        if (libroNuevo.id != -1)
        {
            // encontro el libro, por lo tanto se modifica todo
            libroNuevo.id = codigoISBN;
            printf("\nIngrese titulo del libro: ");
            getchar();
            fgets(libroNuevo.titulo, sizeof(libroNuevo.titulo), stdin);
            printf("\nIngrese anio de publicacion: ");
            scanf("%d", &libroNuevo.anio);
            printf("\nIngrese autor del libro: ");
            getchar();
            fgets(libroNuevo.autor, sizeof(libroNuevo.autor), stdin);
            printf("\nIngrese cantidad de ejemplares: ");
            libroNuevo.cantidad = NumMayorA(0);
            printf("\nLibro modificado:");
            mostrar_libro(libroNuevo);
            fseek(pf, -sizeof(book), SEEK_CUR); // retrocedemos para que el puntero apunte al registro que queremos modificar
            fwrite(&libroNuevo, sizeof(book), 1, pf);
        }
        else // en este else le pedimos al usuario si desea continuar o salir de esta opcion
            printf("\nLibro no encontrado. Intentar otra busqueda o un 0 para finalizar: ");
        printf("\nIngrese el codigo de libro que desee modificar o un 0 para terminar: ");
        scanf("%d", &codigoISBN);
    } while (codigoISBN != 0);
}
void eliminarLibro(book libro, FILE *pf)
{
    FILE *file_aux;
    int codigoISBN;
    file_aux = abrir("aux.dat", "w+b");
    printf("\nIngrese el codigo del libro que desee eliminar: ");
    scanf("%d", &codigoISBN);
    do
    {
        libro = search_file(codigoISBN, pf);
        if (libro.id != -1)
        {
            rewind(pf);
            fread(&libro, sizeof(book), 1, pf);
            while (!feof(pf))
            {
                // con los datos del registro actual, lo almacenamos en el nuevo archivo si es que no sea el mismo codigo que elegimos.
                if (libro.id != codigoISBN)
                    fwrite(&libro, sizeof(book), 1, file_aux);
                fread(&libro, sizeof(book), 1, pf);
            }
            // con el archivo auxiliar completo, hacemos el cambio de nombre de este y eliminamos el viejo
            fclose(pf);
            fclose(file_aux);
            remove(file);
            rename("aux.dat", file);
        }
        else
            printf("\nCodigo inexistente. Ingrese otro o un 0 para terminar");
        printf("\nIngresar otro id o un 0 para finalizar: ");
        scanf("%d", &codigoISBN);
    } while (codigoISBN != 0);
}