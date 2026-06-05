INCLUDE_DIRS = 
LIB_DIRS = 
CC=gcc

CDEFS=
CFLAGS= -O0 -g $(INCLUDE_DIRS) $(CDEFS)
LIBS= -lpthread -lrt

HFILES= 
CFILES= deadline.c incdecthread.c pthread_fifo.c pthread_semaphore.c sequencer.c

SRCS= ${HFILES} ${CFILES}
OBJS= ${CFILES:.c=.o}

ALL_TARGETS = deadline pthread pthread_fifo pthread_semaphore sequencer

all:	$(ALL_TARGETS)

clean:
	-rm -f *.o *.d
	-rm -f $(ALL_TARGETS)

deadline: deadline.o
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $@.o $(LIBS)

posix_clock: posix_clock.o
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $@.o $(LIBS)

incdecthread: incdecthread.o
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $@.o $(LIBS)

pthread_fifo: pthread_fifo.o
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $@.o $(LIBS)

pthread_semaphore: pthread_semaphore.o
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $@.o $(LIBS)

sequencer: sequencer.o
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $@.o $(LIBS)

depend:

.c.o:
	$(CC) $(CFLAGS) -c $<

.PHONY: all clean depend
