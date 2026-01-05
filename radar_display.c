#include "radar_display.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

RadarDisplay* create_display(double min_x, double max_x, double min_y, double max_y) {
    RadarDisplay* display = (RadarDisplay*)malloc(sizeof(RadarDisplay));
    display->min_x = min_x;
    display->max_x = max_x;
    display->min_y = min_y;
    display->max_y = max_y;
    display->width = DISPLAY_WIDTH;
    display->height = DISPLAY_HEIGHT;
    
    clear_display(display);
    return display;
}

void clear_display(RadarDisplay* display) {
    for (int y = 0; y < display->height; y++) {
        for (int x = 0; x < display->width; x++) {
            display->buffer[y][x] = ' ';
        }
        display->buffer[y][display->width] = '\0';
    }
}

void draw_grid(RadarDisplay* display) {
    // Draw border
    for (int x = 0; x < display->width; x++) {
        display->buffer[0][x] = '-';
        display->buffer[display->height - 1][x] = '-';
    }
    for (int y = 0; y < display->height; y++) {
        display->buffer[y][0] = '|';
        display->buffer[y][display->width - 1] = '|';
    }
    
    // Corners
    display->buffer[0][0] = '+';
    display->buffer[0][display->width - 1] = '+';
    display->buffer[display->height - 1][0] = '+';
    display->buffer[display->height - 1][display->width - 1] = '+';
    
    // Draw center crosshairs
    int center_x = display->width / 2;
    int center_y = display->height / 2;
    
    for (int x = 1; x < display->width - 1; x++) {
        if (display->buffer[center_y][x] == ' ') {
            display->buffer[center_y][x] = '-';
        }
    }
    for (int y = 1; y < display->height - 1; y++) {
        if (display->buffer[y][center_x] == ' ') {
            display->buffer[y][center_x] = '|';
        }
    }
    display->buffer[center_y][center_x] = '+';
}

void plot_aircraft(RadarDisplay* display, const AircraftState* aircraft, int num_aircraft, FlightData* flight_data) {
    for (int i = 0; i < num_aircraft; i++) {
        const AircraftState* ac = &aircraft[i];
        
        // Convert world coordinates to screen coordinates
        double norm_x = (ac->x - display->min_x) / (display->max_x - display->min_x);
        double norm_y = (ac->y - display->min_y) / (display->max_y - display->min_y);
        
        int screen_x = (int)(norm_x * (display->width - 2)) + 1;
        int screen_y = (int)((1.0 - norm_y) * (display->height - 2)) + 1;
        
        // Check bounds
        if (screen_x > 0 && screen_x < display->width - 1 && 
            screen_y > 0 && screen_y < display->height - 1) {
            
            // Draw aircraft symbol based on direction
            double angle = atan2(ac->vy, ac->vx) * 180.0 / M_PI;
            char symbol = '>';
            
            if (angle >= -22.5 && angle < 22.5) symbol = '>';           // East
            else if (angle >= 22.5 && angle < 67.5) symbol = '/';       // Northeast
            else if (angle >= 67.5 && angle < 112.5) symbol = '^';      // North
            else if (angle >= 112.5 && angle < 157.5) symbol = '\\';    // Northwest
            else if (angle >= 157.5 || angle < -157.5) symbol = '<';    // West
            else if (angle >= -157.5 && angle < -112.5) symbol = '\\';  // Southwest
            else if (angle >= -112.5 && angle < -67.5) symbol = 'v';    // South
            else symbol = '/';                                           // Southeast
            
            display->buffer[screen_y][screen_x] = symbol;
            
            // Add callsign label
            const char* callsign = ac->callsign;
            int label_len = strlen(callsign);
            int label_x = screen_x + 2;
            
            if (label_x + label_len < display->width - 1) {
                for (int j = 0; j < label_len; j++) {
                    if (label_x + j < display->width - 1) {
                        display->buffer[screen_y][label_x + j] = callsign[j];
                    }
                }
            }
        }
    }
}

void render_display(const RadarDisplay* display) {
    // Clear screen (Windows compatible)
    printf("\033[2J\033[H");
    
    printf("\n");
    for (int y = 0; y < display->height; y++) {
        printf("  %s\n", display->buffer[y]);
    }
    printf("\n");
}

void free_display(RadarDisplay* display) {
    if (display) {
        free(display);
    }
}
