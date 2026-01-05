#include "radar_display_sdl.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;
static TTF_Font* font = NULL;
static int quit = 0;

int init_sdl_display(void) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }
    
    if (TTF_Init() < 0) {
        fprintf(stderr, "SDL_ttf could not initialize! TTF_Error: %s\n", TTF_GetError());
        SDL_Quit();
        return 0;
    }
    
    window = SDL_CreateWindow("Radar Flight Simulator",
                             SDL_WINDOWPOS_CENTERED,
                             SDL_WINDOWPOS_CENTERED,
                             WINDOW_WIDTH, WINDOW_HEIGHT,
                             SDL_WINDOW_SHOWN);
    
    if (window == NULL) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 0;
    }
    
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        fprintf(stderr, "Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 0;
    }
    
    // Try to load a system font
    font = TTF_OpenFont("C:\\Windows\\Fonts\\consola.ttf", 16);
    if (font == NULL) {
        // Try alternative font
        font = TTF_OpenFont("C:\\Windows\\Fonts\\arial.ttf", 16);
        if (font == NULL) {
            fprintf(stderr, "Warning: Could not load font! Text will not display.\n");
        }
    }
    
    return 1;
}

static void draw_text(const char* text, int x, int y, SDL_Color color) {
    if (font == NULL) return;
    
    SDL_Surface* surface = TTF_RenderText_Solid(font, text, color);
    if (surface == NULL) return;
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return;
    }
    
    SDL_Rect destRect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &destRect);
    
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

static void draw_grid(double min_x, double max_x, double min_y, double max_y) {
    // Draw border
    SDL_SetRenderDrawColor(renderer, 0, 150, 150, 255);
    SDL_Rect border = {50, 50, WINDOW_WIDTH - 100, WINDOW_HEIGHT - 150};
    SDL_RenderDrawRect(renderer, &border);
    
    // Draw center crosshairs
    SDL_SetRenderDrawColor(renderer, 0, 100, 100, 255);
    int center_x = WINDOW_WIDTH / 2;
    int center_y = (WINDOW_HEIGHT - 100) / 2 + 50;
    
    // Horizontal line
    SDL_RenderDrawLine(renderer, 50, center_y, WINDOW_WIDTH - 50, center_y);
    // Vertical line
    SDL_RenderDrawLine(renderer, center_x, 50, center_x, WINDOW_HEIGHT - 100);
    
    // Draw grid lines
    SDL_SetRenderDrawColor(renderer, 0, 50, 50, 128);
    for (int i = 1; i < 4; i++) {
        int x = 50 + (WINDOW_WIDTH - 100) * i / 4;
        SDL_RenderDrawLine(renderer, x, 50, x, WINDOW_HEIGHT - 100);
    }
    for (int i = 1; i < 4; i++) {
        int y = 50 + (WINDOW_HEIGHT - 150) * i / 4;
        SDL_RenderDrawLine(renderer, 50, y, WINDOW_WIDTH - 50, y);
    }
    
    // Draw axis labels
    SDL_Color text_color = {0, 200, 200, 255};
    char label[32];
    
    snprintf(label, sizeof(label), "%.0f", min_x);
    draw_text(label, 55, WINDOW_HEIGHT - 90, text_color);
    
    snprintf(label, sizeof(label), "%.0f", max_x);
    draw_text(label, WINDOW_WIDTH - 100, WINDOW_HEIGHT - 90, text_color);
    
    snprintf(label, sizeof(label), "%.0f", min_y);
    draw_text(label, 10, WINDOW_HEIGHT - 105, text_color);
    
    snprintf(label, sizeof(label), "%.0f", max_y);
    draw_text(label, 10, 55, text_color);
}

static void draw_aircraft(const AircraftState* aircraft, double min_x, double max_x, 
                         double min_y, double max_y) {
    // Convert world coordinates to screen coordinates
    double norm_x = (aircraft->x - min_x) / (max_x - min_x);
    double norm_y = (aircraft->y - min_y) / (max_y - min_y);
    
    int screen_x = (int)(norm_x * (WINDOW_WIDTH - 100)) + 50;
    int screen_y = (int)((1.0 - norm_y) * (WINDOW_HEIGHT - 150)) + 50;
    
    // Calculate angle for aircraft direction
    double angle = atan2(aircraft->vy, aircraft->vx);
    
    // Draw aircraft as a triangle
    SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);
    
    int size = 15;
    SDL_Point points[4];
    
    // Front point
    points[0].x = screen_x + (int)(cos(angle) * size);
    points[0].y = screen_y - (int)(sin(angle) * size);
    
    // Left wing
    points[1].x = screen_x + (int)(cos(angle + 2.5) * size * 0.6);
    points[1].y = screen_y - (int)(sin(angle + 2.5) * size * 0.6);
    
    // Back
    points[2].x = screen_x + (int)(cos(angle + M_PI) * size * 0.4);
    points[2].y = screen_y - (int)(sin(angle + M_PI) * size * 0.4);
    
    // Right wing
    points[3].x = screen_x + (int)(cos(angle - 2.5) * size * 0.6);
    points[3].y = screen_y - (int)(sin(angle - 2.5) * size * 0.6);
    
    // Draw filled triangle
    for (int i = 0; i < 3; i++) {
        SDL_RenderDrawLine(renderer, points[i].x, points[i].y, 
                          points[(i + 1) % 4].x, points[(i + 1) % 4].y);
    }
    SDL_RenderDrawLine(renderer, points[3].x, points[3].y, points[0].x, points[0].y);
    
    // Draw trail
    SDL_SetRenderDrawColor(renderer, 0, 150, 50, 100);
    int trail_length = 30;
    for (int i = 0; i < trail_length; i++) {
        int trail_x = screen_x - (int)(cos(angle) * i * 2);
        int trail_y = screen_y + (int)(sin(angle) * i * 2);
        SDL_RenderDrawPoint(renderer, trail_x, trail_y);
    }
    
    // Draw callsign
    SDL_Color callsign_color = {0, 255, 150, 255};
    draw_text(aircraft->callsign, screen_x + 20, screen_y - 10, callsign_color);
    
    // Draw speed
    double speed = sqrt(aircraft->vx * aircraft->vx + aircraft->vy * aircraft->vy);
    char speed_text[32];
    snprintf(speed_text, sizeof(speed_text), "%.0f m/s", speed);
    draw_text(speed_text, screen_x + 20, screen_y + 5, callsign_color);
}

void update_sdl_display(const AircraftState* aircraft, int num_aircraft, 
                        double current_time, double min_x, double max_x, 
                        double min_y, double max_y) {
    // Handle events
    SDL_Event e;
    while (SDL_PollEvent(&e) != 0) {
        if (e.type == SDL_QUIT) {
            quit = 1;
        }
    }
    
    // Clear screen with dark background
    SDL_SetRenderDrawColor(renderer, 10, 20, 30, 255);
    SDL_RenderClear(renderer);
    
    // Draw grid
    draw_grid(min_x, max_x, min_y, max_y);
    
    // Draw title
    SDL_Color title_color = {0, 255, 255, 255};
    draw_text("RADAR FLIGHT SIMULATOR", WINDOW_WIDTH / 2 - 120, 15, title_color);
    
    // Draw time
    char time_text[64];
    snprintf(time_text, sizeof(time_text), "Time: %.1fs", current_time);
    draw_text(time_text, 60, WINDOW_HEIGHT - 60, title_color);
    
    // Draw aircraft
    for (int i = 0; i < num_aircraft; i++) {
        draw_aircraft(&aircraft[i], min_x, max_x, min_y, max_y);
    }
    
    // Draw aircraft info panel
    SDL_Color info_color = {0, 200, 200, 255};
    int info_x = WINDOW_WIDTH / 2 - 200;
    int info_y = WINDOW_HEIGHT - 50;
    
    for (int i = 0; i < num_aircraft; i++) {
        char info[128];
        snprintf(info, sizeof(info), "%s: (%.0f, %.0f)", 
                aircraft[i].callsign, aircraft[i].x, aircraft[i].y);
        draw_text(info, info_x + i * 180, info_y, info_color);
    }
    
    // Present
    SDL_RenderPresent(renderer);
}

int should_close_sdl_display(void) {
    return quit;
}

void cleanup_sdl_display(void) {
    if (font != NULL) {
        TTF_CloseFont(font);
    }
    if (renderer != NULL) {
        SDL_DestroyRenderer(renderer);
    }
    if (window != NULL) {
        SDL_DestroyWindow(window);
    }
    TTF_Quit();
    SDL_Quit();
}
