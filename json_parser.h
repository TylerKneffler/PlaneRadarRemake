#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold velocity change at a specific time
typedef struct {
    double time;        // Time in seconds when velocity changes
    double vx;          // Velocity X component (m/s)
    double vy;          // Velocity Y component (m/s)
} VelocityChange;

// Structure to hold complete flight path data for one aircraft
typedef struct {
    char callsign[16];           // Aircraft identifier (e.g., "A123")
    double start_x;              // Starting X position (meters)
    double start_y;              // Starting Y position (meters)
    int num_velocity_changes;    // Number of velocity changes
    VelocityChange* velocity_changes; // Array of velocity changes
} FlightPath;

// Structure to hold all flight paths
typedef struct {
    int num_flights;
    FlightPath* flights;
} FlightData;

// Function prototypes
FlightData* parse_flight_data(const char* filename);
void free_flight_data(FlightData* data);
void print_flight_data(const FlightData* data);

#endif // JSON_PARSER_H
