#ifndef RADAR_DISPLAY_SDL_H
#define RADAR_DISPLAY_SDL_H

#include "radar_simulation.h"

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800

// Initialize SDL and create window
int init_sdl_display(void);

// Update the radar display
void update_sdl_display(const AircraftState* aircraft, int num_aircraft, 
                        double current_time, double min_x, double max_x, 
                        double min_y, double max_y);

// Check if window should close
int should_close_sdl_display(void);

// Cleanup SDL resources
void cleanup_sdl_display(void);

#endif // RADAR_DISPLAY_SDL_H
