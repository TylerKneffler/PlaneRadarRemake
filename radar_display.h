#ifndef RADAR_DISPLAY_H
#define RADAR_DISPLAY_H

#include "radar_simulation.h"

#define DISPLAY_WIDTH 120
#define DISPLAY_HEIGHT 40

// Structure to hold display settings
typedef struct {
    double min_x, max_x;
    double min_y, max_y;
    int width;
    int height;
    char buffer[DISPLAY_HEIGHT][DISPLAY_WIDTH + 1];
} RadarDisplay;

// Function prototypes
RadarDisplay* create_display(double min_x, double max_x, double min_y, double max_y);
void clear_display(RadarDisplay* display);
void draw_grid(RadarDisplay* display);
void plot_aircraft(RadarDisplay* display, const AircraftState* aircraft, int num_aircraft, FlightData* flight_data);
void render_display(const RadarDisplay* display);
void free_display(RadarDisplay* display);

#endif // RADAR_DISPLAY_H
