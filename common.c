#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"

Flat flats[MAX_FLATS];
Bill bills[MAX_BILLS];
int  nflats = 0, nbills = 0;
Date today;
int  mock_on = 0;

void read_line(const char *prompt, char *buf, int n) {
    printf("%s", prompt);
    if (!fgets(buf, n, stdin)) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';
}

double read_double(const char *prompt) {
    char b[64]; read_line(prompt, b, sizeof b); return atof(b);
}

int read_int(const char *prompt) {
    char b[64]; read_line(prompt, b, sizeof b); return atoi(b);
}

double bill_total(const Bill *b)   { return b->amount + b->late_fee; }
double bill_balance(const Bill *b) { return bill_total(b) - b->paid; }

void refresh_today(void) {
    if (mock_on) return;
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    today.y = tm->tm_year + 1900;
    today.m = tm->tm_mon + 1;
    today.d = tm->tm_mday;
}

void set_mock_date(void) {
    int d = read_int("Mock day (0 = use real date): ");
    if (d == 0) { mock_on = 0; refresh_today(); puts("Using real date."); return; }
    int m = read_int("Mock month: "), y = read_int("Mock year: ");
    if (d < 1 || d > 31 || m < 1 || m > 12 || y < 2000) { puts("Invalid date."); return; }
    today.d = d; today.m = m; today.y = y; mock_on = 1;
    printf("Mock date set to %02d-%02d-%04d\n", d, m, y);
}
