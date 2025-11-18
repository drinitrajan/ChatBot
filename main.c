#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "chat1503C.h"

const char *delimiters = " ?\t\n";

/* Compare tokens case-insensitively */
int compare_token(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2))
            return -1;
        s1++;
        s2++;
    }
    return (*s1 == '\0' && *s2 == '\0') ? 0 : -1;
}

int main(int argc, char *argv[]) {
    char input[MAX_INPUT];
    char *inv[MAX_INPUT];
    char response[MAX_RESPONSE];
    int inc;

    printf("Welcome to the ICT1503C Chatbot. Type 'exit' to quit.\n");

    while (1) {
        printf("\nYou: ");
        if (!fgets(input, sizeof(input), stdin))
            break;

        inc = 0;
        inv[inc] = strtok(input, delimiters);
        while (inv[inc] != NULL && inc < MAX_INPUT - 1) {
            inc++;
            inv[inc] = strtok(NULL, delimiters);
        }

        if (inc == 0)
            continue;

        int exit_code = chatbot_main(inc, inv, response, MAX_RESPONSE);

        printf("Bot: %s\n", response);

        if (exit_code == 1)
            break;
    }

    printf("Goodbye!\n");
    return 0;
}

