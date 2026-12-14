# Apartment Maintenance Collection (C)

Build:  `make`   (or `gcc *.c -o maintenance`)
Run:    `./maintenance`   (Windows: `maintenance.exe`)

| File | Purpose |
|---|---|
| main.c | menu loop |
| common.h / common.c | structs, constants, shared state, input + date helpers |
| flat.c/.h | add flats and owners |
| billing.c/.h | generate monthly bills, late fee after the 10th |
| payment.c/.h | record payments (oldest bill first) |
| report.c/.h | list dues and total pending |
| storage.c/.h | save/load flats.dat and bills.dat |

Menu option 6 sets a mock date, e.g. 15-03-2026, to test the late fee.
