#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

typedef int (*NOD_func)(int, int);
typedef float (*Area_func)(float, float);

typedef struct {
    void* lib_handle;
    NOD_func NOD;
    Area_func Area;
    const char* lib_name;
    const char* description;
} Library;

void print_help(int current_lib) {
    printf("\n input cmd:\n");
    printf("  0 - switch lib (now: lib %d)\n", current_lib);
    printf("  1 <a> <b> - find nod a and b\n");
    printf("  2 <width> <height> - find square\n");
    printf("  q - exit\n\n");
}

int load_library(Library* lib, const char* lib_path, const char* lib_name, const char* desc) {
    if (lib->lib_handle != NULL) {
        dlclose(lib->lib_handle);
    }
    
    printf("load lib %s...\n", lib_name);
    lib->lib_handle = dlopen(lib_path, RTLD_LAZY);
    
    if (!lib->lib_handle) {
        fprintf(stderr, "error load lib: %s\n", dlerror());
        return 0;
    }
    
    lib->NOD = (NOD_func)dlsym(lib->lib_handle, "NOD");
    lib->Area = (Area_func)dlsym(lib->lib_handle, "Area");
    
    if (!lib->NOD || !lib->Area) {
        fprintf(stderr, "error load func: %s\n", dlerror());
        dlclose(lib->lib_handle);
        lib->lib_handle = NULL;
        return 0;
    }
    
    lib->lib_name = lib_name;
    lib->description = desc;
    printf("lib %s successful load: %s\n\n", lib_name, desc);
    
    return 1;
}

int main() {
    Library lib1;
    Library lib2;
    char input[256];
    char cmd[10];
    int arg1, arg2;
    float farg1, farg2;
    int current_lib = 1;
    
    memset(&lib1, 0, sizeof(Library));
    memset(&lib2, 0, sizeof(Library));
    
    if (!load_library(&lib1, "./libimplement1.so", "implement1", "NOD Euclid, rectangle square")) {
        return 1;
    }
    
    if (!load_library(&lib2, "./libimplement2.so", "implement2", "NOD naive, triangle square")) {
        dlclose(lib1.lib_handle);
        return 1;
    }
    
    Library* current = &lib1;
    
    while (1) {
        print_help(current_lib);

        printf("lib %d > ", current_lib);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        input[strcspn(input, "\n")] = '\0';
        
        if (strcmp(input, "q") == 0) {
            printf("exit\n");
            break;
        }
        

        if (strcmp(input, "0") == 0){
            if (current_lib == 1){
                current = &lib2;
                current_lib = 2;
            } else{
                current = &lib1;
                current_lib = 1;
            }
            printf("switching lib %d: %s\n", current_lib, current->description);
            continue;
        }

        if (sscanf(input, "%s", cmd) != 1) {
            printf("unknown command\n");
            continue;
        }
        
        if (strcmp(cmd, "1") == 0) {
            if (sscanf(input, "%*s %d %d", &arg1, &arg2) == 2) {
                printf("NOD(%d, %d) = %d", arg1, arg2, current->NOD(arg1, arg2));
                printf(" (lib: %s)\n", current->description);
            } else {
                printf("error: input error (<> <a> <b>)\n");
            }
        }

        else if (strcmp(cmd, "2") == 0) {
            if (sscanf(input, "%*s %f %f", &farg1, &farg2) == 2) {
                float result = current->Area(farg1, farg2);
                printf("square (%.2f, %.2f) = %.2f", farg1, farg2, result);
                printf(" (lib: %s)\n", current->description);
            } else {
                printf("error: input error (<> <a> <b>)\n");
            }
        }
        else {
            printf("unknown command\n");
        }
    }
    
    if (lib1.lib_handle != NULL) {
        dlclose(lib1.lib_handle);
    }
    if (lib2.lib_handle != NULL) {
        dlclose(lib2.lib_handle);
    }
    
    return 0;
}