/*
 * Apartment Maintenance Collection
 * 1) Add flats & owners  2) Generate monthly bill  3) Record payment
 * 4) List dues & total pending   (+ late fee after the 10th; mock date for testing)
 */
#include <stdio.h>
#include "common.h"
#include "storage.h"
#include "flat.h"
#include "billing.h"
#include "payment.h"
#include "report.h"

int main(void) {
    load_all();
    refresh_today();
    for (;;) {
        printf("=== Apartment Maintenance ===  (today: %02d-%02d-%04d%s)\n",
               today.d, today.m, today.y, mock_on ? " mock" : "");
        puts("1. Add flat & owner\n2. Generate monthly bills\n3. Record payment\n"
             "4. List dues & total pending\n5. Exit\n6. Set mock date");
        switch (read_int("Choice: ")) {
            case 1: add_flat(); break;
            case 2: generate_bills(); break;
            case 3: record_payment(); break;
            case 4: list_dues(); break;
            case 5: save_all(); return 0;
            case 6: set_mock_date(); break;
            default: puts("Invalid choice.");
        }
    }
}
