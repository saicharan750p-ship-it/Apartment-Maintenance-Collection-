CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJS   = main.o common.o storage.o flat.o billing.o payment.o report.o

maintenance: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c common.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o maintenance maintenance.exe flats.dat bills.dat
