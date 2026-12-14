#include <stdio.h>
#include "common.h"
#include "report.h"
#include "billing.h"
#include "storage.h"

void list_dues(void) {
    assess_late_fees();
    save_all();
    double grand = 0;
    int count = 0;
    printf("\nAs of %02d-%02d-%04d%s\n", today.d, today.m, today.y, mock_on ? " (mock date)" : "");
    printf("%-10s %-20s %-12s %12s %10s %12s\n", "Flat", "Owner", "Phone", "Maintenance", "Late fee", "Pending");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < nflats; i++) {
        double lf = 0, pend = 0;
        for (int j = 0; j < nbills; j++) {
            if (bills[j].flat_idx != i) continue;
            double bal = bill_balance(&bills[j]);
            if (bal <= 0.001) continue;
            pend += bal;
            lf   += bills[j].late_fee;
        }
        if (pend > 0.001) {
            printf("%-10s %-20s %-12s %12.2f %10.2f %12.2f\n",
                   flats[i].flat_no, flats[i].owner, flats[i].phone, pend - lf, lf, pend);
            grand += pend; count++;
        }
    }
    if (!count) puts("No pending dues.");
    printf("--------------------------------------------------------------------------------\n");
    printf("Flats with dues: %d    TOTAL PENDING: Rs %.2f\n\n", count, grand);
}
