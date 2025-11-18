#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "chat1503C.h"

/* List of filler/stop words to ignore in entity extraction */
const char *stop_words[] = {"is", "are", "the", "a", "an", NULL};

/* Checks if a token is a filler word */
static int is_stop_word(const char *token) {
    for (int i = 0; stop_words[i] != NULL; i++) {
        if (strcasecmp(token, stop_words[i]) == 0)
            return 1;
    }
    return 0;
}

/* Extract entity skipping stop words, from inv[start_idx] to inv[end_idx] inclusive */
static void extract_entity(int start_idx, int end_idx, char *inv[], char *entity) {
    entity[0] = '\0';
    for (int i = start_idx; i <= end_idx; i++) {
        if (!is_stop_word(inv[i])) {
            if (strlen(entity) > 0)
                strcat(entity, " ");
            strcat(entity, inv[i]);
        }
    }
}

/* Helper to compare tokens case-insensitively */
static int compare_token(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2))
            return 0;
        s1++;
        s2++;
    }
    return (*s1 == '\0' && *s2 == '\0');
}

/* Intent checks */
static int chatbot_is_exit(const char *s) {
    return compare_token(s, "exit") || compare_token(s, "quit");
}
static int chatbot_is_reset(const char *s) {
    return compare_token(s, "reset");
}
static int chatbot_is_save(const char *s) {
    return compare_token(s, "save");
}
static int chatbot_is_load(const char *s) {
    return compare_token(s, "load");
}
static int chatbot_is_question(const char *s) {
    return compare_token(s, "what") || compare_token(s, "where") || compare_token(s, "who");
}

/* Do exit */
static int chatbot_do_exit(int inc, char *inv[], char *response, int n) {
    snprintf(response, n, "Goodbye!");
    return 1;
}

/* Do reset */
static int chatbot_do_reset(int inc, char *inv[], char *response, int n) {
    knowledge_reset();
    snprintf(response, n, "Knowledge base has been reset.");
    return 0;
}

/* Do save */
static int chatbot_do_save(int inc, char *inv[], char *response, int n) {
    char *filename = NULL;
    if (inc == 2) {
        filename = inv[1];
    } else if (inc >= 3 && compare_token(inv[1], "as")) {
        filename = inv[2];
    }
    if (!filename) {
        snprintf(response, n, "Please specify a filename to save.");
        return 0;
    }
    FILE *f = fopen(filename, "w");
    if (!f) {
        snprintf(response, n, "Failed to open file \"%s\" for writing.", filename);
        return 0;
    }
    if (knowledge_write(f) != KBOK) {
        snprintf(response, n, "Failed to save knowledge to file.");
        fclose(f);
        return 0;
    }
    fclose(f);
    snprintf(response, n, "My knowledge has been saved to %s.", filename);
    return 0;
}

/* Do load */
static int chatbot_do_load(int inc, char *inv[], char *response, int n) {
    if (inc < 2) {
        snprintf(response, n, "Please specify a filename to load.");
        return 0;
    }
    FILE *f = fopen(inv[1], "r");
    if (!f) {
        snprintf(response, n, "Failed to open file \"%s\" for reading.", inv[1]);
        return 0;
    }
    if (knowledge_read(f) != KBOK) {
        snprintf(response, n, "Failed to load knowledge from file.");
        fclose(f);
        return 0;
    }
    fclose(f);
    snprintf(response, n, "Loaded knowledge from %s.", inv[1]);
    return 0;
}

/* Remove trailing punctuation from entity */
static void trim_entity(char *entity) {
    size_t len = strlen(entity);
    while (len > 0 && (entity[len-1] == '?' || entity[len-1] == '.' || entity[len-1] == ',')) {
        entity[len-1] = '\0';
        len--;
    }
}

/* Ask user for a response */
static void prompt_user(const char *intent, const char *entity, char *response, int n) {
    printf("I don't know. %s %s?\n", intent, entity);
    printf("Please provide an answer: ");
    if (fgets(response, n, stdin)) {
        size_t len = strlen(response);
        if (len > 0 && response[len - 1] == '\n')
            response[len - 1] = '\0';
    }
}

/* Do question intents (what, where, who); collect entity ignoring filler words */
static int chatbot_do_question(int inc, char *inv[], char *response, int n) {
    if (inc < 2) {
        snprintf(response, n, "Please specify an entity.");
        return 0;
    }

    const char *intent = inv[0];
    char entity[MAX_ENTITY];

    /* Extract entity from tokens [1..inc-1], ignoring filler words */
    extract_entity(1, inc - 1, inv, entity);
    trim_entity(entity);

    if (strlen(entity) == 0) {
        snprintf(response, n, "Please specify a valid entity.");
        return 0;
    }

    int res = knowledge_get(intent, entity, response, n);
    if (res == KBOK)
        return 0;

    prompt_user(intent, entity, response, n);
    if (strlen(response) > 0)
        knowledge_put(intent, entity, response);

    printf("Thank you for teaching me!\n");

    return 0;
}

/* Main chatbot dispatcher */
int chatbot_main(int inc, char *inv[], char *response, int n) {
    if (inc < 1) {
        snprintf(response, n, "");
        return 0;
    }
    if (chatbot_is_exit(inv[0]))
        return chatbot_do_exit(inc, inv, response, n);
    else if (chatbot_is_reset(inv[0]))
        return chatbot_do_reset(inc, inv, response, n);
    else if (chatbot_is_save(inv[0]))
        return chatbot_do_save(inc, inv, response, n);
    else if (chatbot_is_load(inv[0]))
        return chatbot_do_load(inc, inv, response, n);
    else if (chatbot_is_question(inv[0]))
        return chatbot_do_question(inc, inv, response, n);
    else {
        snprintf(response, n, "Sorry, I don't understand \"%s\". I can answer questions beginning with what, where, or who.", inv[0]);
        return 0;
    }
}

