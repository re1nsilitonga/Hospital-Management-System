CC = gcc
CFLAGS = -Iheader -Ic
SRC = c/function.c c/listdin.c c/set.c main.c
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
