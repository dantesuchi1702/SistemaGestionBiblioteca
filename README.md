# Sistema de Gestión de Biblioteca en C

Proyecto desarrollado en lenguaje C como práctica de:

- Estructuras
- Archivos binarios
- Funciones
- Búsqueda de registros
- Modificación de registros
- Eliminación mediante archivo auxiliar

## Funcionalidades

- Agregar libros
- Buscar por ISBN
- Modificar información de un libro
- Eliminar libros
- Mostrar todos los libros

## Estructura

```c
typedef struct{
    int id;
    char titulo[100];
    int anio;
    char autor[100];
    int cantidad;
} book;
```

## Archivo de prueba

El repositorio incluye `libros.dat` con registros precargados para facilitar las pruebas.
## Compilación

```bash
gcc codigoSGB.c -o biblioteca
```
