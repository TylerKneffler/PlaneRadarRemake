#include "radar_simulation.h"
#include "radar_display.h"
#include "radar_display_sdl.h"
#include <math.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

// Set to 1 for SDL GUI mode, 0 for console mode
#define USE_SDL_GUI 1

SimulationState* create_simulation(FlightData* flight_data, double time_step, double max_time) {
    if (!flight_data) return NULL;
    
    SimulationState* sim = (SimulationState*)malloc(sizeof(SimulationState));
    sim->num_aircraft = flight_data->num_flights;
    sim->aircraft = (AircraftState*)calloc(sim->num_aircraft, sizeof(AircraftState));
    sim->current_time = 0.0;
    sim->time_step = time_step;
    sim->max_time = max_time;
    
    // Initialize aircraft states
    for (int i = 0; i < sim->num_aircraft; i++) {
        FlightPath* flight = &flight_data->flights[i];
        AircraftState* state = &sim->aircraft[i];
        
        strncpy(state->callsign, flight->callsign, 15);
        state->callsign[15] = '\0';
        state->x = flight->start_x;
        state->y = flight->start_y;
        state->next_change_idx = 0;
        
        // Set initial velocity (from first velocity change at time 0)
        if (flight->num_velocity_changes > 0 && flight->velocity_changes[0].time == 0.0) {
            state->vx = flight->velocity_changes[0].vx;
            state->vy = flight->velocity_changes[0].vy;
            state->next_change_idx = 1;
        } else {
            state->vx = 0.0;
            state->vy = 0.0;
        }
    }
    
    return sim;
}

void update_simulation(SimulationState* sim, FlightData* flight_data) {
    if (!sim || !flight_data) return;
    
    // Update each aircraft
    for (int i = 0; i < sim->num_aircraft; i++) {
        AircraftState* state = &sim->aircraft[i];
        FlightPath* flight = &flight_data->flights[i];
        
        // Check if we need to apply a velocity change
        while (state->next_change_idx < flight->num_velocity_changes) {
            VelocityChange* vc = &flight->velocity_changes[state->next_change_idx];
            
            if (vc->time <= sim->current_time) {
                state->vx = vc->vx;
                state->vy = vc->vy;
                state->next_change_idx++;
            } else {
                break;
            }
        }
        
        // Update position based on current velocity
        state->x += state->vx * sim->time_step;
        state->y += state->vy * sim->time_step;
    }
    
    sim->current_time += sim->time_step;
}

void print_simulation_state(const SimulationState* sim) {
    if (!sim) return;
    
    printf("\n=== Time: %.2f seconds ===\n", sim->current_time);
    printf("%-10s %12s %12s %12s %12s %10s\n", 
           "Callsign", "X (m)", "Y (m)", "Vx (m/s)", "Vy (m/s)", "Speed");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < sim->num_aircraft; i++) {
        const AircraftState* state = &sim->aircraft[i];
        double speed = sqrt(state->vx * state->vx + state->vy * state->vy);
        
        printf("%-10s %12.2f %12.2f %12.2f %12.2f %10.2f\n",
               state->callsign, state->x, state->y, state->vx, state->vy, speed);
    }
}

void run_simulation(FlightData* flight_data, double time_step, double max_time) {
    if (!flight_data) return;
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║           RADAR FLIGHT SIMULATION - STARTING                       ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n");
    printf("\nSimulation Parameters:\n");
    printf("  Time Step: %.2f seconds\n", time_step);
    printf("  Max Time: %.2f seconds\n", max_time);
    printf("  Aircraft Count: %d\n", flight_data->num_flights);
    
    SimulationState* sim = create_simulation(flight_data, time_step, max_time);
    
    if (!sim) {
        fprintf(stderr, "Error: Failed to create simulation\n");
        return;
    }
    
#if USE_SDL_GUI
    // Initialize SDL GUI
    if (!init_sdl_display()) {
        fprintf(stderr, "Error: Failed to initialize SDL display\n");
        fprintf(stderr, "Make sure SDL2 and SDL2_ttf DLLs are in the same directory.\n");
        free_simulation(sim);
        return;
    }
    printf("\nSDL Window opened. Close window or press Ctrl+C to exit.\n\n");
#endif
    
    // Calculate display bounds from flight data
    double min_x = 1e9, max_x = -1e9, min_y = 1e9, max_y = -1e9;
    for (int i = 0; i < flight_data->num_flights; i++) {
        FlightPath* flight = &flight_data->flights[i];
        if (flight->start_x < min_x) min_x = flight->start_x;
        if (flight->start_x > max_x) max_x = flight->start_x;
        if (flight->start_y < min_y) min_y = flight->start_y;
        if (flight->start_y > max_y) max_y = flight->start_y;
        
        // Estimate bounds based on velocities
        double x = flight->start_x;
        double y = flight->start_y;
        for (int j = 0; j < flight->num_velocity_changes; j++) {
            VelocityChange* vc = &flight->velocity_changes[j];
            double next_time = (j + 1 < flight->num_velocity_changes) ? 
                              flight->velocity_changes[j + 1].time : max_time;
            double dt = next_time - vc->time;
            x += vc->vx * dt;
            y += vc->vy * dt;
            
            if (x < min_x) min_x = x;
            if (x > max_x) max_x = x;
            if (y < min_y) min_y = y;
            if (y > max_y) max_y = y;
        }
    }
    
    // Add padding
    double padding_x = (max_x - min_x) * 0.1;
    double padding_y = (max_y - min_y) * 0.1;
    min_x -= padding_x;
    max_x += padding_x;
    min_y -= padding_y;
    max_y += padding_y;
    
#if !USE_SDL_GUI
    RadarDisplay* display = create_display(min_x, max_x, min_y, max_y);
    printf("\nPress Ctrl+C to stop simulation early...\n");
    SLEEP_MS(2000);
#endif
    
    // Run simulation loop with visualization
    while (sim->current_time < max_time) {
        update_simulation(sim, flight_data);
        
#if USE_SDL_GUI
        // Check if window was closed
        if (should_close_sdl_display()) {
            printf("\nWindow closed by user.\n");
            break;
        }
        
        // Update SDL display every frame
        update_sdl_display(sim->aircraft, sim->num_aircraft, sim->current_time,
                          min_x, max_x, min_y, max_y);
        
        SLEEP_MS(50); // ~20 FPS
#else
        // Update console display every 0.5 seconds
        if (fmod(sim->current_time, 0.5) < time_step * 0.5) {
            clear_display(display);
            draw_grid(display);
            plot_aircraft(display, sim->aircraft, sim->num_aircraft, flight_data);
            render_display(display);
            
            // Print time and aircraft info
            printf("Time: %.1fs | ", sim->current_time);
            for (int i = 0; i < sim->num_aircraft; i++) {
                const AircraftState* ac = &sim->aircraft[i];
                double speed = sqrt(ac->vx * ac->vx + ac->vy * ac->vy);
                printf("%s:(%.0f,%.0f)[%.0fm/s] ", ac->callsign, ac->x, ac->y, speed);
            }
            printf("\n");
            
            SLEEP_MS(100); // Slow down for visibility
        }
#endif
    }
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║           RADAR FLIGHT SIMULATION - COMPLETED                      ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n");
    
#if USE_SDL_GUI
    cleanup_sdl_display();
#else
    free_display(display);
#endif
    free_simulation(sim);
}

void free_simulation(SimulationState* sim) {
    if (!sim) return;
    
    if (sim->aircraft) {
        free(sim->aircraft);
    }
    
    free(sim);
}
