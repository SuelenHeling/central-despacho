CC = gcc
CFLAGS = -Wall -Wextra
OBJS = main.o instalacao.o chamado.o equipe.o historico.o
TARGET = programa

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
ifeq ($(OS),Windows_NT)
	del /Q *.o $(TARGET).exe 2>nul
else
	rm -f $(OBJS) $(TARGET)
endif