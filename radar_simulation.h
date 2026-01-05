#ifndef RADAR_SIMULATION_H
#define RADAR_SIMULATION_H

#include "json_parser.h"
#include <stdlib.h>

// Structure to hold current aircraft state
typedef struct {
    char callsign[16];
    double x;           // Current X position (meters)
    double y;           // Current Y position (meters)
    double vx;          // Current X velocity (m/s)
    double vy;          // Current Y velocity (m/s)
    int next_change_idx; // Index of next velocity change to apply
} AircraftState;

// Structure to hold complete simulation state
typedef struct {
    int num_aircraft;
    AircraftState* aircraft;
    double current_time;
    double time_step;       // Simulation time step (seconds)
    double max_time;        // Maximum simulation time (seconds)
} SimulationState;

// Function prototypes
SimulationState* create_simulation(FlightData* flight_data, double time_step, double max_time);
void update_simulation(SimulationState* sim, FlightData* flight_data);
void print_simulation_state(const SimulationState* sim);
void run_simulation(FlightData* flight_data, double time_step, double max_time);
void free_simulation(SimulationState* sim);

#endif // RADAR_SIMULATION_H
