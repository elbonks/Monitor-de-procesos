CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
SRC = src/main.c src/parser.c src/ui.c
OBJ = $(SRC:.c=.o)
TARGET = mini-htop
