#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#define MAX_LINE 100

#define MAX_MACROS 10

#define MAX_BODY_LINES 50

typedef struct {

 char name[20];

 char param[20];

 char body[MAX_BODY_LINES][MAX_LINE];

 int body_lines;

} Macro;

Macro macros[MAX_MACROS];

int macro_count = 0,i;

void trim(char* str) {

 str[strcspn(str, "\n")] = '\0';

}

int is_macro_def(char* line) {

 return strcmp(line, "MACRO") == 0;

}

int is_macro_end(char* line) {

 return strcmp(line, "MEND") == 0;

}

void store_macro(FILE* fp) {

 char line[MAX_LINE];

 fgets(line, MAX_LINE, fp);

 trim(line);

 Macro m;

 m.body_lines = 0;

 sscanf(line, "%s %s", m.name, m.param);

 while (fgets(line, MAX_LINE, fp)) {

 trim(line);

 if (is_macro_end(line)) break;

 strcpy(m.body[m.body_lines++], line);

 }

 macros[macro_count++] = m;

}

int find_macro(char* name) {

 for ( i = 0; i < macro_count; i++) {

 if (strcmp(macros[i].name, name) == 0) return i;

 }

 return -1;

}

void expand_macro(FILE* out, int index, char* arg) {

 for ( i = 0; i < macros[index].body_lines; i++) {

 char* pos = strstr(macros[index].body[i], macros[index].param);

 if (pos != NULL) {

 char temp[MAX_LINE];

 int len = pos - macros[index].body[i];

 strncpy(temp, macros[index].body[i], len);

 temp[len] = '\0';

 strcat(temp, arg);

 strcat(temp, pos + strlen(macros[index].param));

 fprintf(out, "%s\n", temp);

 } else {

 fprintf(out, "%s\n", macros[index].body[i]);

 }
}

}

int main() {

 FILE* input = fopen("input.asm", "r");

 FILE* output = fopen("output.asm", "w");

 if (!input || !output) {

 printf("Error opening file.\n");

 return 1;

 }

 char line[MAX_LINE];

 while (fgets(line, MAX_LINE, input)) {

 trim(line);

 if (is_macro_def(line)) {

 store_macro(input);

 } else {

 char token1[20], token2[20];

 sscanf(line, "%s %s", token1, token2);

 int index = find_macro(token1);

 if (index != -1) {

 expand_macro(output, index, token2);

 } else {

 fprintf(output, "%s\n", line);

 }

 }

 }

 fclose(input);

 fclose(output);

 printf("Macro expansion complete. Output saved to 'output.asm'\n");

 return 0;

}

Input file: save this program with the name of input.asm

MACRO

INCR &ARG1

LOAD &ARG1

ADD =1

STORE &ARG1

MEND

