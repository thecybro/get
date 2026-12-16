#include<stdio.h>
#include<string.h>
#include<stdlib.h>

char* read_file(const char *path);
int put_to_file(const char *content, const char *path, const char *mode);

int main(int argc, char *argv[]) {
    if (argc <= 1) {
        const char *arg0 = argv[0];
        fprintf(stderr, "Usage: %s <options>\n\n", arg0);
        fprintf(stderr, "%s --version (or -v)                  prints version\n", arg0);
        fprintf(stderr, "%s <filename>                         prints content to terminal\n", arg0);
        fprintf(stderr, "%s <filename> > <output_filename>     writes content to output_filename\n", arg0);
        fprintf(stderr, "%s <filename> >> <output_filename>    appends content to output_filename\n", arg0);
        return 1;
    }

    if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0) {
        printf("get v0.1.0\n");
        return 0;
    }

    char* content;
    if (argc > 1) {
        content = read_file(argv[1]);
    }

    if (argc > 2) {
        const char *arg2 = argv[2];
        char output_path;
        
        if (argc > 3) {
            output_path = *argv[3];
        } else {
            perror("expected an output file");
            return 0;
        }
        
        if (strcmp(arg2, ">")) {
            put_to_file(content, &output_path, "w");
        } else if (strcmp(arg2, ">>")) {
            put_to_file(content, &output_path, "a");
        } else {
            perror("invalid argument (use '>' or '>>')");
        }        
    } else {
        printf("%s\n", content);
    }

    return 0;
}

char* read_file(const char *path) {
    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        perror("failed to open the file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    rewind(file);
    
    if (length < 0) {
        fclose(file);
        return NULL;
    }

    // 1 extra for null terminator
    char* buffer = malloc(length + 1);
    if (buffer == NULL) {
        perror("failed to allocate memory");
        return NULL;
    }

    size_t bytes_read = fread(buffer, 1, length, file);
    buffer[bytes_read] = '\0';

    fclose(file);
    return buffer;
}

int put_to_file(const char *content, const char *path, const char *mode) {
    FILE *file = fopen(path, mode);
    if (file == NULL) {
        perror("failed to open file");
        return 0;
    }

    if (fputs(content, file) == EOF) {
        perror("failed to write/append to file");
        fclose(file);
        return 1;
    }

    fclose(file);
    return 1;
}