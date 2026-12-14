#include <stdio.h>
#include "common.h"
#include "payment.h"
#include "flat.h"
#include "billing.h"
#include "storage.h"

void record_payment(void) {
    char no[10];
    read_line("Flat number: ", no, sizeof no);
    int idx = find_flat(no);
    if (idx < 0) { puts("Flat not found."); return; }
    assess_late_fees();

    double due = 0;
    for (int i = 0; i < nbills; i++)
        if (bills[i].flat_idx == idx) due += bill_balance(&bills[i]);
    printf("Flat %s (%s) currently owes Rs %.2f\n", flats[idx].flat_no, flats[idx].owner, due);
    if (due <= 0.001) { puts("Nothing due."); return; }

    double pay = read_double("Payment amount (Rs): ");
    if (pay <= 0)          { puts("Invalid amount."); return; }
    if (pay > due + 0.001) { puts("Amount exceeds dues; payment rejected."); return; }

    double left = pay;   /* oldest bills first (stored in creation order) */
    for (int i = 0; i < nbills && left > 0.001; i++) {
        if (bills[i].flat_idx != idx) continue;
        double bal = bill_balance(&bills[i]);
        if (bal <= 0.001) continue;
        double use = left < bal ? left : bal;
        bills[i].paid += use;
        left -= use;
    }
    save_all();
    printf("Recorded Rs %.2f. Remaining due: Rs %.2f\n", pay, due - pay);
}
