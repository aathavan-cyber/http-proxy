CC=gcc
CFLAGS=-Wall -Wextra -O2
OBJS=main.o proxy.o epoll_mgr.o client.o server.o http.o

proxy: $(OBJS)
	$(CC) $(CFLAGS) -o proxy $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o proxy