#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct Node {
    char *line;
    struct Node *next;
} Node;

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    FILE *output = stdout;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc >= 2) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3) {
        struct stat s1, s2;
        stat(argv[1], &s1);
        if (stat(argv[2], &s2) == 0) {
            if (s1.st_ino == s2.st_ino) {
                fprintf(stderr, "Input and output file must differ\n");
                exit(1);
            }
        }
        output = fopen(argv[2], "w");
        if (output == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    }

    Node *head = NULL;
    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, input) != -1) {
        Node *node = malloc(sizeof(Node));
        if (node == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        node->line = strdup(line);
        if (node->line == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        node->next = head;
        head = node;
    }
    free(line);

    Node *curr = head;
    while (curr != NULL) {
        fprintf(output, "%s", curr->line);
        Node *tmp = curr;
        curr = curr->next;
        free(tmp->line);
        free(tmp);
    }

    if (input != stdin) fclose(input);
    if (output != stdout) fclose(output);

    return 0;
}
