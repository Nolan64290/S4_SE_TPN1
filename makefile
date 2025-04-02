# Compilateur et options
CC = gcc
CCFLAGS = -Wall

# Nom des exécutables
EXEC_PENDU = pendu
EXEC_GAGNE = programmes/gagne
EXEC_PERD = programmes/perd

# Fichiers sources et objets pour pendu
SRCS_PENDU = pendu.c proc.c fonctions.c
OBJS_PENDU = $(SRCS_PENDU:.c=.o)

# Fichiers source et objets pour gagne et perd
SRCS_GAGNE = programmes/gagne.c
SRCS_PERD = programmes/perd.c
OBJS_GAGNE = programmes/gagne.o
OBJS_PERD = programmes/perd.o

# Règle principale : compilation de tous les exécutables
all: $(EXEC_PENDU) $(EXEC_GAGNE) $(EXEC_PERD)

# Compilation de pendu
$(EXEC_PENDU): $(OBJS_PENDU)
	$(CC) $(CCFLAGS) -o $(EXEC_PENDU) $(OBJS_PENDU)

# Compilation de gagne et de perd (dans programmes/)
$(EXEC_GAGNE): $(OBJS_GAGNE)
	$(CC) $(CCFLAGS) -o $(EXEC_GAGNE) $(OBJS_GAGNE)

$(EXEC_PERD): $(OBJS_PERD)
	$(CC) $(CCFLAGS) -o $(EXEC_PERD) $(OBJS_PERD)

# Compilation des fichiers objets
%.o: %.c
	$(CC) $(CCFLAGS) -c $< -o $@

# Nettoyage des fichiers objets et exécutables
clean:
	rm -f $(OBJS_PENDU) $(OBJS_GAGNE) $(OBJS_PERD) $(EXEC_PENDU) $(EXEC_GAGNE) $(EXEC_PERD)