CC = gcc
CFLAGS = -Iheader -Ic
SRC = c/auth.c c/listdin.c c/set.c c/load.c c/map.c c/denah.c c/manajer.c c/queue.c c/save.c c/exit.c c/user.c c/stack.c c/minum.c main.c
OBJ = $(SRC:.c=.o)
EXEC = main

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) -o $(EXEC) $(OBJ)

# Rule untuk meng-compile .c menjadi .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f c/*.o *.o $(EXEC)
