CC = gcc
CFLAGS = -Wall -Wextra -02 -Iinclude
SRC = src/main.c src/parser.c src/ui.c
OBJ = $(SRC:.c=.o)
TARGET = mini-htop
