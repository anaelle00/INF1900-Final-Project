##################################################
# Makefile principal.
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

# Nom du projet
PROJECTNAME=main

# Fichiers sources
PRJSRC= main.cpp LineDetector.cpp ObstacleDetector.cpp navigation.cpp stateMachine.cpp

# Inclusions additionnels 
INC= -I../lib

# Librairie a lier 
LIBS= -L../lib -lRobot

# Niveau d'optimization
OPTLEVEL=s

# Programmer ID - 
AVRDUDE_PROGRAMMERID=usbasp


####### variables #######

#compilateur utilise
CC=avr-gcc
#pour copier le contenu d'un fichier objet vers un autre
OBJCOPY=avr-objcopy
#pour permettre le transfert vers le microcontroleur
AVRDUDE=avrdude
#pour supprimer les fichiers lorsque l'on appel make clean
REMOVE=rm -f
# HEXFORMAT -- format pour les fichiers produient .hex
HEXFORMAT=ihex


####### Options de compilation #######

# Flags pour le compilateur en C
CFLAGS=-I. -I/usr/include/simavr -MMD $(INC) -g -mmcu=$(MCU) -O$(OPTLEVEL) \
	-std=c++14 -fshort-enums \
	-funsigned-bitfields -funsigned-char \
	-Wall -DF_CPU=8000000UL

# Flag supplémentaire pour retirer le bogue de "array subscript 0 is outside array bounds" sur avr-gcc v12
GCCVERSION := $(shell expr `$(CC) -dumpversion | cut -f1 -d.` \>= 12)
ifeq "$(GCCVERSION)" "1"
    CFLAGS += --param=min-pagesize=0
endif

# Flags pour le compilateur en C++
CXXFLAGS=-fno-exceptions

# Linker pour lier les librairies utilisees
LDFLAGS=-Wl,-Map,$(TRG).map -mmcu=$(MCU)


####### Cible (Target) #######

#Nom des cibles par defaut
TRG=$(PROJECTNAME).elf
HEXROMTRG=$(PROJECTNAME).hex
HEXTRG=$(HEXROMTRG) $(PROJECTNAME).ee.hex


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

# Creation des cibles Phony (permet d'utiliser les commandes make all, make install et make clean)
.PHONY: all install clean debug

# Compilation complète du projet
all: LIBRARY $(TRG) $(HEXROMTRG)

# Compilation de la bibliothèque avant le projet 
LIBRARY:
	@echo "Building library"
	$(MAKE) -C ../lib

# Implementation de la cible
$(TRG): $(OBJDEPS)
	$(CC) $(LDFLAGS) -o $(TRG) $(OBJDEPS) \
	-lm $(LIBS)

# Production des fichiers objets

# De C a objet
%.o: %.c
	$(CC) $(CFLAGS) -c $<
# De C++ a objet
%.o: %.cpp
	$(CC) $(CFLAGS) $(CXXFLAGS) -c $<

# Verification des dependances (header dependencies)
-include *.d

# Production des fichiers hex a partir des fichiers elf
%.hex: %.elf
	$(OBJCOPY) -j .text -j .data -O $(HEXFORMAT) $< $@

# Make install ( permet de compiler le projet puis d'ecrire le programme en memoire flash dans notre microcontroleur. )
install: LIBRARY $(HEXROMTRG)
	$(AVRDUDE) -c $(AVRDUDE_PROGRAMMERID) \
	-p $(MCU) -P usb -e -U flash:w:$(HEXROMTRG)

# Ajout des options de débogage 
debug: CXXFLAGS += -DDEBUG -g
debug: CFLAGS += -DDEBUG
debug: all install

# Suppression des fichiers générés  
clean:
	$(REMOVE) $(TRG) $(TRG).map $(OBJDEPS) $(HEXTRG) *.d
	$(MAKE) -C ../lib clean