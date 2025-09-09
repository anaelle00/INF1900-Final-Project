##################################################
# Makefile librairie.
#
# Ecole Polytechnique de Montreal
# Departement de genie informatique
# Cours inf1900
# 
# Equipe 6174
# 2025
##################################################

# Nom du microcontroleur cible
MCU=atmega324pa

# Nom de la librairie 
NAME=libRobot

# Fichiers sources
PRJSRC= $(wildcard *.c) $(wildcard *.cpp) 

# Niveau d'optimization
OPTLEVEL=s


####### variables #######

#compilateur utilise
CC=avr-gcc

#Pour la création de bibliothèque statique compatible AVR 
AR=avr-ar

#pour supprimer les fichiers lorsque l'on appel make clean
REMOVE=rm -f


####### Options de compilation #######

# Flags pour le compilateur en C
CFLAGS=-I.  -MMD -g -mmcu=$(MCU) -O$(OPTLEVEL) \
	-std=c++14 -fshort-enums \
	-funsigned-bitfields -funsigned-char \
	-Wall

# Flag supplémentaire pour retirer le bogue de "array subscript 0 is outside array bounds" sur avr-gcc v12
GCCVERSION := $(shell expr `$(CC) -dumpversion | cut -f1 -d.` \>= 12)
ifeq "$(GCCVERSION)" "1"
    CFLAGS += --param=min-pagesize=0
endif

# Flags pour le compilateur en C++
CXXFLAGS=-fno-exceptions


####### Cible (Target) #######

#Nom de la cible
TRG=$(NAME).a

####### Definition de tout les fichiers objets #######

# Cette fonction permet de differencier les fichiers .c des fichiers .cpp
# Fichier C
CFILES=$(filter %.c, $(PRJSRC))
# Fichier C++
CPPFILES=$(filter %.cpp, $(PRJSRC))

# Liste de tout les fichiers objet que nous devons creer
OBJDEPS=$(CFILES:.c=.o) \
	$(CPPFILES:.cpp=.o)
	

####### Creation des commandes du Makefile ####### 

# Creation des cibles Phony (Phony Target)
# Permet d'utiliser les commandes make all, make install et make clean
.PHONY: all install clean

# Make all 
all: $(TRG)

# Implementation de la cible
$(TRG): $(OBJDEPS)
	@echo "Creating AVR static library: $(TRG)"
	$(AR) rcs $(TRG) $(OBJDEPS)

# Production des fichiers object
# De C a objet
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
# De C++ a objet
%.o: %.cpp
	$(CC) $(CFLAGS) $(CXXFLAGS) -c $< -o $@

# Verification des dependances (header dependencies)
-include *.d

#Suppression les fichiers générés pour garder un environnement propre
clean:
	@echo "Deleting AVR static library: $(TRG) $(OBJDEPS)"
	$(REMOVE) $(TRG) $(OBJDEPS) *.d