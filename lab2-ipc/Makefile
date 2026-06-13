CC = gcc
CFLAGS = -Wall -g

TARGETS = myshell pipe shared_memory msg_thread

all: $(TARGETS)

myshell: myshell.c
	$(CC) $(CFLAGS) -o $@ $<

pipe: pipe.c
	$(CC) $(CFLAGS) -o $@ $<

shared_memory: shared_memory.c
	$(CC) $(CFLAGS) -o $@ $<

msg_thread: msg_thread.c
	$(CC) $(CFLAGS) -pthread -o $@ $<

clean:
	rm -f $(TARGETS)
