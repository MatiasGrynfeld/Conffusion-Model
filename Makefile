# Compilador de C a utilizar
CC = gcc

# Flags para el compilador:
# -g: Incluye informacion de debugging (para usar con gdb y valgrind)
# -Wall: Para que aparezcan todos los warnings
# -I: indica donde buscar archivos .h
CFLAGS = -g -Wall -Isrc -Itests

# Nombre del archivo ejecutable que se generara
EXEC = conffusion_model

# Archivos fuente (.c) a compilar.
SRCS = src/main.c tests/tests.c tests/math.c src/math/tensor.c
DST = build/

# --- Reglas de Compilacion ---

all: $(EXEC)

$(EXEC): $(SRCS)
	$(CC) $(CFLAGS) -o ${DST}/$(EXEC) $(SRCS)

run: $(EXEC)
	./${DST}/$(EXEC)

test: $(EXEC)
	./${DST}/$(EXEC) --test

clean:
	rm -f ${DST}/$(EXEC)

.PHONY: all run test valgrind clean