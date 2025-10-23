CC=g++
CFLAGS=-c -Wall

all: football temperature

football: football.o
	$(CC) football.o -o football

temperature: temperature.o
	$(CC) temperature.o -o temperature

%.o: %.c %.h
	$(CC) $(CFLAGS) $<

clean:
	rm -rf football
	rm -rf temperature
	rm -rf *.o
