OBJECTS= ./build/ccom.o ./build/ccom_process.o ./build/lexer_process.o ./build/lexer.o
INCLUDES= -I./

all: ${OBJECTS}
	g++ main.cpp ${INCLUDES} ${OBJECTS} -g -o ./main

./build/ccom.o: ./ccom.cpp
	g++ ./ccom.cpp ${INCLUDES} -o ./build/ccom.o -g -c

./build/ccom_process.o: ./ccom_process.cpp
	g++ ./ccom_process.cpp ${INCLUDES} -o ./build/ccom_process.o -g -c

./build/lexer_process.o: ./lexer_process.cpp
	g++ ./lexer_process.cpp ${INCLUDES} -o ./build/lexer_process.o -g -c

./build/lexer.o: ./lexer.cpp
	g++ ./lexer.cpp ${INCLUDES} -o ./build/lexer.o -g -c

clean:
	rm ./main
	rm -rf ${OBJECTS}