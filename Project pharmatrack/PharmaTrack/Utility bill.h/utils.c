#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

void safeFgets(char *buf, int len);
void getPassword(char *buf, int len);
int getIntPrompt(const char *prompt);
float getFloatPrompt(const char *prompt);

int isValidDate(int d, int m, int y);
int isValidNameString(const char *str);

#endif
