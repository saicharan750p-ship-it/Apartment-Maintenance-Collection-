#include <stdio.h>
#include "common.h"
#include "storage.h"

void save_all(void) {
    FILE *f = fopen(FLATS_FILE, "wb");
    if (f) { fwrite(&nflats, sizeof nflats, 1, f); fwrite(flats, sizeof(Flat), nflats, f); fclose(f); }
    f = fopen(BILLS_FILE, "wb");
    if (f) { fwrite(&nbills, sizeof nbills, 1, f); fwrite(bills, sizeof(Bill), nbills, f); fclose(f); }
}

void load_all(void) {
    FILE *f = fopen(FLATS_FILE, "rb");
    if (f) {
        if (fread(&nflats, sizeof nflats, 1, f) != 1 || nflats < 0 || nflats > MAX_FLATS) nflats = 0;
        else if (fread(flats, sizeof(Flat), nflats, f) != (size_t)nflats) nflats = 0;
        fclose(f);
    }
    f = fopen(BILLS_FILE, "rb");
    if (f) {
        if (fread(&nbills, sizeof nbills, 1, f) != 1 || nbills < 0 || nbills > MAX_BILLS) nbills = 0;
        else if (fread(bills, sizeof(Bill), nbills, f) != (size_t)nbills) nbills = 0;
        fclose(f);
    }
}
