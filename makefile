#Makefile de Prueba

HOME = .

SRC = $(HOME)/src
OBJ = $(HOME)/obj
BIN = $(HOME)/bin
LIB = $(HOME)/lib
INCLUDE = $(HOME)/include

#.......................................................

all: $(BIN)/Demo \
	 $(BIN)/Gestionar \
	 $(BIN)/Terminal 

#.......................................................

$(BIN)/Demo: $(OBJ)/Demo.o \
			 $(LIB)/libPersonaje.a \
			 $(LIB)/libCodDec.a \
			 $(LIB)/libGeneradorAleatorioEnteros.a
	g++ -o $(BIN)/Demo \
		   $(OBJ)/Demo.o \
	     -L$(LIB) -lPersonaje -lCodDec -lGeneradorAleatorioEnteros

$(BIN)/Gestionar: $(OBJ)/Gestionar.o \
			 $(LIB)/libPersonaje.a \
			 $(LIB)/libCodDec.a \
			 $(LIB)/libGeneradorAleatorioEnteros.a
	g++ -o $(BIN)/Gestionar \
		   $(OBJ)/Gestionar.o \
	     -L$(LIB) -lPersonaje -lCodDec -lGeneradorAleatorioEnteros

$(BIN)/Terminal: $(OBJ)/Terminal.o \
			 $(LIB)/libPersonaje.a \
			 $(LIB)/libCodDec.a \
			 $(LIB)/libGeneradorAleatorioEnteros.a
	g++ -o $(BIN)/Terminal \
		   $(OBJ)/Terminal.o \
	     -L$(LIB) -lPersonaje -lCodDec -lGeneradorAleatorioEnteros

#.......................................................

$(OBJ)/Demo.o: $(SRC)/Demo.cpp \
			   $(INCLUDE)/Personaje.h \
			   $(INCLUDE)/Arma.h \
			   $(INCLUDE)/CodDec.h \
			   $(INCLUDE)/GeneradorAleatorioEnteros.h
	g++ -c -o $(OBJ)/Demo.o \
			  $(SRC)/Demo.cpp \
			-I$(INCLUDE) -std=c++11

$(OBJ)/Gestionar.o: $(SRC)/Gestionar.cpp \
			   $(INCLUDE)/Personaje.h \
			   $(INCLUDE)/Arma.h \
			   $(INCLUDE)/CodDec.h \
			   $(INCLUDE)/GeneradorAleatorioEnteros.h
	g++ -c -o $(OBJ)/Gestionar.o \
			  $(SRC)/Gestionar.cpp \
			-I$(INCLUDE) -std=c++11

$(OBJ)/Terminal.o: $(SRC)/Terminal.cpp \
			   $(INCLUDE)/Personaje.h \
			   $(INCLUDE)/Arma.h \
			   $(INCLUDE)/CodDec.h \
			   $(INCLUDE)/GeneradorAleatorioEnteros.h
	g++ -c -o $(OBJ)/Terminal.o \
			  $(SRC)/Terminal.cpp \
			-I$(INCLUDE) -std=c++11

$(OBJ)/Arma.o: $(SRC)/Arma.cpp \
			   $(INCLUDE)/Arma.h \
			   $(INCLUDE)/Configuracion.h \
			   $(INCLUDE)/CodDec.h \
			   $(INCLUDE)/GeneradorAleatorioEnteros.h
	g++ -c -o $(OBJ)/Arma.o \
			  $(SRC)/Arma.cpp \
			-I$(INCLUDE) -std=c++11

$(OBJ)/Personaje.o: $(SRC)/Personaje.cpp \
			   		$(INCLUDE)/Personaje.h \
			   		$(INCLUDE)/Inventario.h \
			   		$(INCLUDE)/Arma.h \
			   		$(INCLUDE)/Configuracion.h \
			        $(INCLUDE)/CodDec.h \
			   		$(INCLUDE)/GeneradorAleatorioEnteros.h
	g++ -c -o $(OBJ)/Personaje.o \
			  $(SRC)/Personaje.cpp \
			-I$(INCLUDE) -std=c++11
			
$(OBJ)/Inventario.o: $(SRC)/Inventario.cpp \
			   		 $(INCLUDE)/Inventario.h \

	g++ -c -o $(OBJ)/Inventario.o \
			  $(SRC)/Inventario.cpp \
			-I$(INCLUDE) -std=c++11

$(OBJ)/CodDec.o: $(SRC)/CodDec.cpp \
                 $(INCLUDE)/CodDec.h
	g++ -c -o $(OBJ)/CodDec.o \
              $(SRC)/CodDec.cpp \
            -I$(INCLUDE) -std=c++11

$(OBJ)/GeneradorAleatorioEnteros.o: $(SRC)/GeneradorAleatorioEnteros.cpp \
			   						$(INCLUDE)/GeneradorAleatorioEnteros.h
	g++ -c -o $(OBJ)/GeneradorAleatorioEnteros.o \
			  $(SRC)/GeneradorAleatorioEnteros.cpp \
			-I$(INCLUDE) -std=c++11
#.......................................................

$(LIB)/libPersonaje.a: $(OBJ)/Personaje.o \
					   $(OBJ)/Inventario.o \
					   $(OBJ)/Arma.o
	ar -rvs $(LIB)/libPersonaje.a $(OBJ)/Personaje.o $(OBJ)/Inventario.o $(OBJ)/Arma.o

$(LIB)/libCodDec.a: $(OBJ)/CodDec.o
	ar -rvs $(LIB)/libCodDec.a $(OBJ)/CodDec.o

$(LIB)/libGeneradorAleatorioEnteros.a: $(OBJ)/GeneradorAleatorioEnteros.o
	ar -rvs $(LIB)/libGeneradorAleatorioEnteros.a $(OBJ)/GeneradorAleatorioEnteros.o
#.......................................................

clean: clean_objs clean_libs

mr_proper: clean clean_bins

clean_objs:
	@echo
	@echo Eliminando módulos objeto...
	@-rm $(OBJ)/*.o
	@echo Módulos objeto eliminados.

clean_libs:
	@echo
	@echo Eliminando bibliotecas...
	@-rm $(LIB)/*.a
	@echo Bibliotecas eliminadas.

clean_bins:
	@echo
	@echo Eliminando ejecutables...
	@-rm $(BIN)/*
	@echo Ejecutables eliminados.
