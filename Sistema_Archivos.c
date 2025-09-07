#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME 255
#define MAX_FILES 100
#define HIST_SIZE 100

typedef struct INode {
    int id;
    char name[MAX_NAME];
    size_t size;
    int permissions; // 1: lectura, 2: escritura, 4: ejecución
    bool is_directory;
    struct INode* parent;
    struct INode* children[MAX_FILES];
    int child_count;
} INode;

INode* root;
INode* current_dir;
int inode_count = 0;
char command_history[HIST_SIZE][MAX_NAME + 10];
int history_count = 0;

INode* create_inode(const char* name, bool is_directory) {
    INode* node = (INode*)malloc(sizeof(INode));
    node->id = inode_count++;
    strncpy(node->name, name, MAX_NAME);
    node->size = 0;
    node->permissions = 7; 
    node->is_directory = is_directory;
    node->parent = NULL;
    node->child_count = 0;
    return node;
}

void init_filesystem(const char* path) {
    root = create_inode(path, true);
    current_dir = root;
}

void create_file(const char* name, bool is_directory) {
    INode* node = create_inode(name, is_directory);
    node->parent = current_dir;
    current_dir->children[current_dir->child_count++] = node;
    printf("%s creado.\n", name);
}

void list_files(INode* dir, bool recursive) {
    for (int i = 0; i < dir->child_count; i++) {
        printf("%s (ID: %d) %s, Permisos: %d\n", dir->children[i]->name, dir->children[i]->id,
               dir->children[i]->is_directory ? "<DIR>" : "<FILE>", dir->children[i]->permissions);
        if (recursive && dir->children[i]->is_directory) {
            list_files(dir->children[i], true);
        }
    }
}

void delete_file(const char* name) {
    for (int i = 0; i < current_dir->child_count; i++) {
        if (strcmp(current_dir->children[i]->name, name) == 0) {
            free(current_dir->children[i]);
            for (int j = i; j < current_dir->child_count - 1; j++) {
                current_dir->children[j] = current_dir->children[j + 1];
            }
            current_dir->child_count--;
            printf("%s eliminado.\n", name);
            return;
        }
    }
    printf("Archivo no encontrado.\n");
}

void search_files(INode* dir, const char* name) {
    for (int i = 0; i < dir->child_count; i++) {
        if (strstr(dir->children[i]->name, name)) {
            printf("%s (ID: %d) %s, Permisos: %d\n", dir->children[i]->name, dir->children[i]->id,
                   dir->children[i]->is_directory ? "<DIR>" : "<FILE>", dir->children[i]->permissions);
        }
        if (dir->children[i]->is_directory) {
            search_files(dir->children[i], name);
        }
    }
}

void rename_file(const char* old_name, const char* new_name) {
    for (int i = 0; i < current_dir->child_count; i++) {
        if (strcmp(current_dir->children[i]->name, old_name) == 0) {
            strncpy(current_dir->children[i]->name, new_name, MAX_NAME);
            printf("%s renombrado a %s.\n", old_name, new_name);
            return;
        }
    }
    printf("Archivo no encontrado.\n");
}

void change_permissions(const char* name, int permissions) {
    for (int i = 0; i < current_dir->child_count; i++) {
        if (strcmp(current_dir->children[i]->name, name) == 0) {
            current_dir->children[i]->permissions = permissions;
            printf("Permisos de %s cambiados a %d.\n", name, permissions);
            return;
        }
    }
    printf("Archivo no encontrado.\n");
}

void change_directory(const char* name) {
    if (strcmp(name, "..") == 0) {
        if (current_dir->parent != NULL) {
            current_dir = current_dir->parent;
        }
    } else {
        for (int i = 0; i < current_dir->child_count; i++) {
            if (strcmp(current_dir->children[i]->name, name) == 0 && current_dir->children[i]->is_directory) {
                current_dir = current_dir->children[i];
                return;
            }
        }
        printf("Directorio no encontrado.\n");
    }
}

void handle_command(const char* command) {
    char name[MAX_NAME];
    char new_name[MAX_NAME];
    int permissions;

    if (history_count < HIST_SIZE) {
        strcpy(command_history[history_count++], command);
    }

    if (sscanf(command, "crear %s", name) == 1) {
        create_file(name, false);
    } else if (sscanf(command, "concretando %s", name) == 1) {
        create_file(name, true);
    } else if (sscanf(command, "eliminar %s", name) == 1) {
        delete_file(name);
    } else if (sscanf(command, "renombrar %s %s", name, new_name) == 2) {
        rename_file(name, new_name);
    } else if (sscanf(command, "permisos %s %d", name, &permissions) == 2) {
        change_permissions(name, permissions);
    } else if (sscanf(command, "buscar %s", name) == 1) {
        search_files(current_dir, name);
    } else if (strcmp(command, "listar") == 0) {
        list_files(current_dir, false);
    } else if (strcmp(command, "listar -r") == 0) {
        list_files(current_dir, true);
    } else if (sscanf(command, "cd %s", name) == 1) {
        change_directory(name);
    } else if (strcmp(command, "historial") == 0) {
        for (int i = 0; i < history_count; i++) {
            printf("%s\n", command_history[i]);
        }
    } else {
        printf("Comando no reconocido.\n");
    }
}

void save_node(FILE* file, INode* node) {
    fprintf(file, "%d %s %zu %d %d %d\n", node->id, node->name, node->size, node->permissions, node->is_directory, node->child_count);
    for (int i = 0; i < node->child_count; i++) {
        save_node(file, node->children[i]);
    }
}

void save_filesystem(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Error al abrir el archivo para guardar");
        return;
    }
    save_node(file, root);
    fclose(file);
}

INode* load_node(FILE* file) {
    INode* node = (INode*)malloc(sizeof(INode));
    fscanf(file, "%d %s %zu %d %d %d\n", &node->id, node->name, &node->size, &node->permissions, &node->is_directory, &node->child_count);
    inode_count = (node->id >= inode_count) ? node->id + 1 : inode_count;
    for (int i = 0; i < node->child_count; i++) {
        node->children[i] = load_node(file);
        node->children[i]->parent = node;
    }
    return node;
}

void load_filesystem(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error al abrir el archivo para cargar");
        return;
    }
    root = load_node(file);
    current_dir = root;
    fclose(file);
}

int main() {
    char path[MAX_NAME];
    printf("Ingrese la ruta inicial: ");
    fgets(path, sizeof(path), stdin);
    path[strcspn(path, "\n")] = 0;

    init_filesystem(path);
    load_filesystem("filesystem.dat");

    char command[MAX_NAME + 10];
    while (true) {
        printf("Directorio actual: %s\n", current_dir->name);
        printf("Ingrese un comando: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; 
        if (strcmp(command, "salir") == 0) {
            save_filesystem("filesystem.dat");
            break;
        }
        handle_command(command);
    }

    return 0;
}
