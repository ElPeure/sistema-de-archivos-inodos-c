# Sistema de archivos simple en C

Simulación de un sistema de archivos jerárquico por consola, hecho en C. Cada archivo o carpeta es un nodo (tipo inodo) con nombre, permisos, un puntero al padre y una lista de hijos, así que toda la estructura queda como un árbol en memoria.

Al escribir `salir`, el árbol se guarda en `filesystem.dat` y se vuelve a cargar la próxima vez que se abre el programa.

## Comandos

| Comando | Qué hace |
|---|---|
| `crear nombre` | Crea un archivo |
| `concretando nombre` | Crea un directorio |
| `eliminar nombre` | Elimina un archivo o directorio |
| `renombrar nombre nuevo_nombre` | Cambia el nombre |
| `listar` / `listar -r` | Lista el directorio actual (`-r` lo hace de forma recursiva) |
| `buscar nombre` | Busca en todo el árbol |
| `cd nombre` | Entra a un directorio |
| `historial` | Muestra los comandos anteriores |
| `permisos nombre N` | Cambia los permisos |
| `salir` | Guarda y cierra |

Los permisos funcionan como en Unix, sumando valores: 1 es lectura, 2 escritura y 4 ejecución. Por ejemplo, 3 es lectura + escritura, 5 es lectura + ejecución, 6 es escritura + ejecución y 7 son todos.

## Compilar y ejecutar

```bash
gcc Sistema_Archivos.c -o fs
./fs
```
