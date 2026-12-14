#include <stdio.h>
#include <string.h>
#include "common.h"
#include "flat.h"
#include "storage.h"

int find_flat(const char *flat_no) {
    for (int i = 0; i < nflats; i++)
        if (strcmp(flats[i].flat_no, flat_no) == 0) return i;
    return -1;
}

void add_flat(void) {
    if (nflats >= MAX_FLATS) { puts("Flat limit reached."); return; }
    Flat f;
    read_line("Flat number (e.g. A-101): ", f.flat_no, sizeof f.flat_no);
    if (!f.flat_no[0])             { puts("Flat number required."); return; }
    if (find_flat(f.flat_no) >= 0) { puts("That flat already exists."); return; }
    read_line("Owner name: ", f.owner, sizeof f.owner);
    read_line("Phone: ", f.phone, sizeof f.phone);
    f.monthly_charge = read_double("Monthly maintenance (Rs): ");
    if (f.monthly_charge <= 0) { puts("Charge must be positive."); return; }
    flats[nflats++] = f;
    save_all();
    printf("Added flat %s (%s).\n", f.flat_no, f.owner);
}
