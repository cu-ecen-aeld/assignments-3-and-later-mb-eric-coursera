# For cross compilation use:
# make CROSS_COMPILE=aarch64-none-linux-gnu-

CC=$(CROSS_COMPILE)gcc
CFLAGS=-Wall -g


aesdsocket: aesdsocket.o thread_slist.o POSIX_Timer.o
	$(CC) $< -o $@

aesdsocket.o: aesdsocket.c
	$(CC) -c $< -o $@

llisttest: llisttest.o
	$(CC)  $< -o $@

llisttest.o: llisttest.c
	$(CC) -c $< -o $@

POSIX_Timer.o: POSIX_Timer.c
	$(CC) -c $< -o $@

thread_slist.o: thread_slist.c thread_slist.h
	$(CC) -c $< -o $@

thread_slist_test.o: thread_slist_test.c thread_slist.o
	$(CC) -c $< -o $@

thread_slist_test: thread_slist_test.o thread_slist.o
	$(CC) $(CFLAGS) $^ -o $@

all: aesdsocket

default: aesdsocket

clean:
	rm -f  *.o aesdsocket llisttest a.out alarm thread_timer
