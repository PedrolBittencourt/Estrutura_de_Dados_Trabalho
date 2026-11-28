CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic

TARGET = campeonato
SRCS = main.c team.c teamlist.c match.c matchlist.c leitura.c resultados.c saida.c
OBJS = $(SRCS:.c=.o)

.PHONY: all run clean

all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c leitura.h matchlist.h match.h saida.h resultados.h teamlist.h team.h
team.o: team.c team.h
teamlist.o: teamlist.c teamlist.h team.h
match.o: match.c match.h
matchlist.o: matchlist.c matchlist.h match.h
leitura.o: leitura.c leitura.h matchlist.h match.h teamlist.h team.h
resultados.o: resultados.c resultados.h matchlist.h match.h teamlist.h team.h
saida.o: saida.c saida.h matchlist.h match.h teamlist.h team.h

clean:
	rm -f $(OBJS) $(TARGET) classificacao.csv
