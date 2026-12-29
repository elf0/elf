CC ?= cc
PKG_CONFIG ?= pkg-config
CFLAGS ?= -O2 -g
WARNINGS ?= -Wall -Wextra
UV_CFLAGS := $(shell $(PKG_CONFIG) --cflags libuv 2>/dev/null)
UV_LIBS := $(shell $(PKG_CONFIG) --libs libuv 2>/dev/null)

.PHONY: all check-libuv clean legacy-elf
all: check-libuv
	$(MAKE) server client

check-libuv:
	@$(PKG_CONFIG) --exists libuv || { echo "libuv development package not found (pkg-config module: libuv). Install the libuv headers and development library." >&2; exit 1; }

%.o: %.c
	$(CC) $(CFLAGS) $(WARNINGS) $(UV_CFLAGS) -c $< -o $@

Connection.o: Connection.c Connection.h Type.h Buffer.h DPool.h Packet.h
Client.o: Client.c Connection.h Type.h Buffer.h DPool.h Packet.h Stack.h
Server.o: Server.c Connection.h Type.h Buffer.h DPool.h Packet.h Stack.h

server: Server.o Connection.o
	$(CC) $^ $(UV_LIBS) -o $@

client: Client.o Connection.o
	$(CC) $^ $(UV_LIBS) -o $@

# elf.c is a separate historical entry point and is not part of the default client/server build.
legacy-elf: elf.o
	$(CC) $^ -o elf-legacy

clean:
	rm -f *.o server client elf-legacy
