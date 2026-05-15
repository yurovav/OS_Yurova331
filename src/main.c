#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <crypt.h>

char *alphabet;
int n;
char *target_hash;
char *salt;

int found = 0;

void generate(char *buffer, int position) {
    int len = strlen(alphabet);

    if (found) return;

    if (position == n) {
        buffer[n] = '\0';

        char *res = crypt(buffer, salt);

        if (res && strcmp(res, target_hash) == 0) {
            printf("%s\n", buffer);
            found = 1;
        }

        return;
    }

    for (int i = 0; i < len; i++) {
        buffer[position] = alphabet[i];
        generate(buffer, position + 1);
    }
}

int main(int argc, char *argv[]) {
    int opt;

    while ((opt = getopt(argc, argv, "a:n:h:s:")) != -1) {
        switch (opt) {
            case 'a':
                alphabet = optarg;
                break;
            case 'n':
                n = atoi(optarg);
                break;
            case 'h':
                target_hash = optarg;
                break;
            case 's':
                salt = optarg;
                break;
            default:
                fprintf(stderr, "Usage: -a -n -h -s\n");
                return 1;
        }
    }

    if (!alphabet || !target_hash || !salt || n <= 0) {
        fprintf(stderr, "Invalid args\n");
        return 1;
    }

    char *buffer = malloc(n + 1);

    if (!buffer) {
        fprintf(stderr, "malloc error\n");
        return 1;
    }

    generate(buffer, 0);

    if (!found) {
        fprintf(stderr, "Hash not found\n");
    }

    free(buffer);

    return 0;
}
