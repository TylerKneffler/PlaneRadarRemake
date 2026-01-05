CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = radar_sim
SOURCES = main.c json_parser.c radar_simulation.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS) -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe

run: $(TARGET)
	./$(TARGET) flight_data.json

# Dependencies
main.o: main.c json_parser.h radar_simulation.h
json_parser.o: json_parser.c json_parser.h
radar_simulation.o: radar_simulation.c radar_simulation.h json_parser.h
