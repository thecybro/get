#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void print_usage(const char *command) {
    fprintf(stderr, "usage: %s <input file/input text> < -w/-a > <output file>\n", command);
}

char *read_file(const char *path);
int put_to_file(const char *content, const char *path, const char *mode);

int main(int argc, const char *argv[]) {
    if (argc <= 0) {
        print_usage(argv[0]);
        return 0;
    }

    if (
        (argc > 1) && 
        (strcmp(argv[1], "-v") == 0)
        && strcmp(argv[1], "--version") == 0
    ) 
    {
        fprintf(stderr, "%s v0.1.0", argv[0]);
        return 0;
    }

    if (argc > 1) {
        const char *input_path = argv[1];
        char *content = read_file(input_path);

        // reading file failed, so maybe it's not a file,
        // so we take that as a literal string to use as content
        if (content == NULL) {
            // allocate memory equal to it in content
            content = malloc(strlen(argv[1] + 1));
            if (content != NULL) {
                // we have now allocated memory, so now we can copy
                // it to content
                strcpy(content, argv[1]);
            }
        }

        if (argc == 2) {
            printf("%s\n", content);
            free(content);
            return 0;
        } 

        if (argc == 3) {
            fprintf(stderr, "invalid number of arguments\n");
            print_usage(argv[0]);
            free(content);
            return 1;
        }

        const char *flag = argv[2];
        const char *output_path = argv[3];

        if (strcmp(flag, "-w") == 0) {
            put_to_file(content, output_path, "w");
        } else if (strcmp(flag, "-a") == 0) {
            put_to_file(content, output_path, "a");
        }

        free(content);
    }
    
    return 0;
} 

char *read_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        // we will try to open file first, if that fails
        // we will use that as a normal text content
        // to write to file(or display in terminal)
        // perror("error opening the file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    unsigned long length = ftell(file);
    rewind(file);
    if (length == 0) {
        fclose(file);
        return NULL;
    }

    char* buffer = malloc(length + 1);
    if (buffer == NULL) {
        perror("failed to allocate memory");
        return NULL;
    }
    
    size_t bytes_read = fread(buffer, 1, length, file);
    if (bytes_read == 0) {
        perror("failed to read content from file");
        return NULL;
    }
    
    fclose(file);
    return buffer;
}

int put_to_file(const char *content, const char *path, const char *mode) {
    FILE *file = fopen(path, mode);
    if (file == NULL) {
        perror("failed to open file to write");
        return 1;
    }

    size_t file_size = strlen(content);
    
    if (fwrite(content, 1, file_size, file) == 1) {
        perror("failed to write to file");
        return 1;
    }

    return 0;
}
