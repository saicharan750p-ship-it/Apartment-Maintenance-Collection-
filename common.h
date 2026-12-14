#ifndef COMMON_H
#define COMMON_H

#define MAX_FLATS   200
#define MAX_BILLS   5000
#define DUE_DAY     10
#define LATE_FEE    100.0   /* flat late fee per overdue bill (Rs) */
#define FLATS_FILE  "flats.dat"
#define BILLS_FILE  "bills.dat"

typedef struct {
    char   flat_no[10];
    char   owner[50];
    char   phone[15];
    double monthly_charge;
} Flat;

typedef struct {
    int    flat_idx;
    int    month, year;
    double amount;      /* maintenance */
    double late_fee;    /* 0 until assessed */
    double paid;
} Bill;

typedef struct { int y, m, d; } Date;

/* shared program state (defined in common.c) */
extern Flat flats[MAX_FLATS];
extern Bill bills[MAX_BILLS];
extern int  nflats, nbills;
extern Date today;
extern int  mock_on;

/* input helpers */
void   read_line(const char *prompt, char *buf, int n);
double read_double(const char *prompt);
int    read_int(const char *prompt);

/* bill helpers */
double bill_total(const Bill *b);
double bill_balance(const Bill *b);

/* date helpers */
void refresh_today(void);
void set_mock_date(void);

#endif
