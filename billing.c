#include <stdio.h>
#include "common.h"
#include "billing.h"
#include "storage.h"

/* Overdue once today is later than the 10th of the bill's month. */
static int is_overdue(const Bill *b) {
    if (today.y != b->year)  return today.y > b->year;
    if (today.m != b->month) return today.m > b->month;
    return today.d > DUE_DAY;
}

void assess_late_fees(void) {
    for (int i = 0; i < nbills; i++)
        if (bills[i].late_fee == 0 && bill_balance(&bills[i]) > 0.001 && is_overdue(&bills[i]))
            bills[i].late_fee = LATE_FEE;
}

void generate_bills(void) {
    if (nflats == 0) { puts("No flats yet."); return; }
    int m = read_int("Bill month (1-12): ");
    int y = read_int("Bill year: ");
    if (m < 1 || m > 12 || y < 2000) { puts("Invalid month/year."); return; }
    int created = 0;
    for (int i = 0; i < nflats; i++) {
        int exists = 0;
        for (int j = 0; j < nbills; j++)
            if (bills[j].flat_idx == i && bills[j].month == m && bills[j].year == y) { exists = 1; break; }
        if (exists || nbills >= MAX_BILLS) continue;
        Bill b = { i, m, y, flats[i].monthly_charge, 0.0, 0.0 };
        bills[nbills++] = b;
        created++;
    }
    save_all();
    printf("Generated %d bill(s) for %02d/%d. Due by the %dth; late fee Rs %.2f after that.\n",
           created, m, y, DUE_DAY, LATE_FEE);
}
