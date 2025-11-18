#ifndef CHAT1503C_H
#define CHAT1503C_H

#include <stdio.h>

#define MAX_INPUT 256
#define MAX_INTENT 32
#define MAX_ENTITY 64
#define MAX_RESPONSE 256

#define KBOK 0
#define KBNOTFOUND -1
#define KBINVALID -2
#define KBNOMEM -3

/* Function prototypes */
int chatbot_main(int inc, char *inv[], char *response, int n);

int knowledge_get(const char *intent, const char *entity, char *response, int n);
int knowledge_put(const char *intent, const char *entity, const char *response);
int knowledge_read(FILE *f);
int knowledge_write(FILE *f);
void knowledge_reset(void);

#endif

