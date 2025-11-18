#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "chat1503C.h"

typedef struct {
    char entity[MAX_ENTITY];
    char response[MAX_RESPONSE];
} KBEntry;

#define MAX_ENTRIES 100

static KBEntry what_db[MAX_ENTRIES];
static int what_count = 0;

static KBEntry where_db[MAX_ENTRIES];
static int where_count = 0;

static KBEntry who_db[MAX_ENTRIES];
static int who_count = 0;

/* Helper case-insensitive compare */
static int compare_token(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2))
            return 0;
        s1++;
        s2++;
    }
    return (*s1 == '\0' && *s2 == '\0');
}

/* Get pointer to DB by intent */
static KBEntry* get_db(const char *intent, int *count) {
    if (compare_token(intent, "what")) {
        *count = what_count;
        return what_db;
    } else if (compare_token(intent, "where")) {
        *count = where_count;
        return where_db;
    } else if (compare_token(intent, "who")) {
        *count = who_count;
        return who_db;
    } else {
        *count = 0;
        return NULL;
    }
}

/* Set count for intent */
static void set_count(const char *intent, int count) {
    if (compare_token(intent, "what"))
        what_count = count;
    else if (compare_token(intent, "where"))
        where_count = count;
    else if (compare_token(intent, "who"))
        who_count = count;
}

int knowledge_get(const char *intent, const char *entity, char *response, int n) {
    int count;
    KBEntry *db = get_db(intent, &count);
    if (!db)
        return KBINVALID;

    for (int i = 0; i < count; i++) {
        if (compare_token(db[i].entity, entity)) {
            strncpy(response, db[i].response, n - 1);
            response[n - 1] = '\0';
            return KBOK;
        }
    }
    return KBNOTFOUND;
}

int knowledge_put(const char *intent, const char *entity, const char *response) {
    int count;
    KBEntry *db = get_db(intent, &count);
    if (!db)
        return KBINVALID;

    for (int i = 0; i < count; i++) {
        if (compare_token(db[i].entity, entity)) {
            strncpy(db[i].response, response, MAX_RESPONSE - 1);
            db[i].response[MAX_RESPONSE - 1] = '\0';
            return KBOK;
        }
    }
    if (count >= MAX_ENTRIES)
        return KBNOMEM;

    strncpy(db[count].entity, entity, MAX_ENTITY - 1);
    db[count].entity[MAX_ENTITY - 1] = '\0';
    strncpy(db[count].response, response, MAX_RESPONSE - 1);
    db[count].response[MAX_RESPONSE - 1] = '\0';

    set_count(intent, count + 1);
    return KBOK;
}

void knowledge_reset(void) {
    what_count = where_count = who_count = 0;
}

int knowledge_write(FILE *f) {
    if (!f)
        return KBINVALID;

    fprintf(f, "[what]\n");
    for (int i = 0; i < what_count; i++) {
        fprintf(f, "%s=%s\n", what_db[i].entity, what_db[i].response);
    }
    fprintf(f, "\n[where]\n");
    for (int i = 0; i < where_count; i++) {
        fprintf(f, "%s=%s\n", where_db[i].entity, where_db[i].response);
    }
    fprintf(f, "\n[who]\n");
    for (int i = 0; i < who_count; i++) {
        fprintf(f, "%s=%s\n", who_db[i].entity, who_db[i].response);
    }
    return KBOK;
}

int knowledge_read(FILE *f) {
    if (!f)
        return KBINVALID;

    knowledge_reset();
    char line[MAX_INPUT];
    char section[MAX_INTENT] = "";
    char *equal_pos;

    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '[') {
            char *end_bracket = strchr(line, ']');
            if (!end_bracket)
                return KBINVALID;
            size_t len = end_bracket - line - 1;
            if (len >= sizeof(section))
                return KBINVALID;
            strncpy(section, line + 1, len);
            section[len] = '\0';
            continue;
        }

        if (line[0] == '\0' || line[0] == ';')
            continue;

        equal_pos = strchr(line, '=');
        if (!equal_pos)
            return KBINVALID;

        *equal_pos = '\0';
        char *key = line;
        char *val = equal_pos + 1;

        if (compare_token(section, "what") || compare_token(section, "where") || compare_token(section, "who")) {
            if (knowledge_put(section, key, val) != KBOK)
                return KBINVALID;
        }
    }
    return KBOK;
}

