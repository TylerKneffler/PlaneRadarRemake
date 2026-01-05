#include "json_parser.h"
#include "radar_simulation.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    const char* filename = "flight_data.json";
    double time_step = 0.1;  // 100ms time step
    double max_time = 45.0;  // 45 seconds simulation
    
    // Check for command line arguments
    if (argc > 1) {
        filename = argv[1];
    }
    if (argc > 2) {
        time_step = atof(argv[2]);
    }
    if (argc > 3) {
        max_time = atof(argv[3]);
    }
    
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║              RADAR FLIGHT PATH SIMULATOR v1.0                      ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n");
    printf("\nLoading flight data from: %s\n", filename);
    
    // Parse the flight data from JSON
    FlightData* flight_data = parse_flight_data(filename);
    
    if (!flight_data) {
        fprintf(stderr, "Error: Failed to parse flight data\n");
        return 1;
    }
    
    // Print parsed flight data
    print_flight_data(flight_data);
    
    // Run the simulation
    run_simulation(flight_data, time_step, max_time);
    
    // Cleanup
    free_flight_data(flight_data);
    
    printf("\nSimulation completed successfully!\n");
    
    return 0;
}
