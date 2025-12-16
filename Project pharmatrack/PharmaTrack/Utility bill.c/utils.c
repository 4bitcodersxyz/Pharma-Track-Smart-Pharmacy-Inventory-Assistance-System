#include "utils.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#ifdef _WIN32
    #include <conio.h>
    #define GETCHAR _getch
#else
    #include <termios.h>
    #include <unistd.h>
    #define GETCHAR getchar
#endif

#define YEAR_MIN 2024
#define YEAR_MAX 2050

void safeFgets(char *buf, int len) {
    if (fgets(buf, len, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t ln = strcspn(buf, "\n");
    buf[ln] = '\0';
}

#ifndef _WIN32
static void set_terminal_echo(int enable) {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    if (!enable) tty.c_lflag &= ~ECHO;
    else tty.c_lflag |= ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}
#endif

void getPassword(char *buf, int len) {
    int i = 0;
    int ch;

#ifndef _WIN32
    set_terminal_echo(0);
#endif

    while (i < len - 1 && (ch = GETCHAR()) != '\n' && ch != '\r') {
        if (ch == 127 || ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (ch >= 32) {
            buf[i++] = (char)ch;
            printf("*");
        }
    }
    buf[i] = '\0';
    printf("\n");

#ifndef _WIN32
    set_terminal_echo(1);
#endif
}

int getIntPrompt(const char *prompt) {
    char line[128];
    long val;
    while (1) {
        printf("%s", prompt);
        safeFgets(line, sizeof(line));
        if (line[0] == '\0') continue;
        char *end;
        val = strtol(line, &end, 10);
        if (end == line || *end != '\0') continue;
        return (int)val;
    }
}

float getFloatPrompt(const char *prompt) {
    char line[128];
    double val;
    while (1) {
        printf("%s", prompt);
        safeFgets(line, sizeof(line));
        if (line[0] == '\0') continue;
        char *end;
        val = strtod(line, &end);
        if (end == line || *end != '\0') continue;
        return (float)val;
    }
}

int isValidDate(int d, int m, int y) {
    if (y < YEAR_MIN || y > YEAR_MAX) return 0;
    if (m < 1 || m > 12) return 0;

    int daysInMonth[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))
        daysInMonth[2] = 29;

    return d >= 1 && d <= daysInMonth[m];
}

int isValidNameString(const char *str) {
    if (!str || strlen(str) == 0) return 0;
    if (str[0] == '-') return 0;

    int allDigits = 1;
    for (int i = 0; str[i]; i++) {
        if (!isdigit(str[i])) {
            allDigits = 0;
            break;
        }
    }
    return !allDigits;
}
