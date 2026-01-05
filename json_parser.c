#include "json_parser.h"
#include <ctype.h>

// Simple JSON parser for our specific format
// This is a lightweight parser specifically designed for our flight data format

static void skip_whitespace(const char** ptr) {
    while (**ptr && isspace(**ptr)) {
        (*ptr)++;
    }
}

static int expect_char(const char** ptr, char expected) {
    skip_whitespace(ptr);
    if (**ptr == expected) {
        (*ptr)++;
        return 1;
    }
    return 0;
}

static char* parse_string(const char** ptr) {
    skip_whitespace(ptr);
    if (**ptr != '"') return NULL;
    (*ptr)++;
    
    const char* start = *ptr;
    while (**ptr && **ptr != '"') {
        (*ptr)++;
    }
    
    size_t len = *ptr - start;
    char* result = (char*)malloc(len + 1);
    strncpy(result, start, len);
    result[len] = '\0';
    
    if (**ptr == '"') (*ptr)++;
    return result;
}

static double parse_number(const char** ptr) {
    skip_whitespace(ptr);
    char* end;
    double value = strtod(*ptr, &end);
    *ptr = end;
    return value;
}

static int find_key(const char** ptr, const char* key) {
    skip_whitespace(ptr);
    if (**ptr != '"') return 0;
    
    const char* start = *ptr + 1;
    const char* temp = start;
    
    while (*temp && *temp != '"') temp++;
    
    size_t len = temp - start;
    if (len == strlen(key) && strncmp(start, key, len) == 0) {
        *ptr = temp + 1;
        skip_whitespace(ptr);
        if (**ptr == ':') {
            (*ptr)++;
            return 1;
        }
    }
    return 0;
}

FlightData* parse_flight_data(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        return NULL;
    }
    
    // Read entire file into memory
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char* content = (char*)malloc(file_size + 1);
    fread(content, 1, file_size, file);
    content[file_size] = '\0';
    fclose(file);
    
    FlightData* data = (FlightData*)malloc(sizeof(FlightData));
    data->num_flights = 0;
    data->flights = NULL;
    
    const char* ptr = content;
    skip_whitespace(&ptr);
    
    if (!expect_char(&ptr, '{')) {
        free(content);
        free(data);
        return NULL;
    }
    
    // Parse "flights" array
    while (*ptr && *ptr != '}') {
        skip_whitespace(&ptr);
        if (find_key(&ptr, "flights")) {
            skip_whitespace(&ptr);
            if (!expect_char(&ptr, '[')) continue;
            
            // Count flights first
            const char* temp = ptr;
            int count = 0;
            int depth = 1;
            while (*temp && depth > 0) {
                if (*temp == '[') depth++;
                else if (*temp == ']') depth--;
                else if (*temp == '{' && depth == 1) count++;
                temp++;
            }
            
            data->num_flights = count;
            data->flights = (FlightPath*)calloc(count, sizeof(FlightPath));
            
            // Parse each flight
            int flight_idx = 0;
            while (*ptr && *ptr != ']' && flight_idx < count) {
                skip_whitespace(&ptr);
                if (!expect_char(&ptr, '{')) break;
                
                FlightPath* flight = &data->flights[flight_idx];
                
                while (*ptr && *ptr != '}') {
                    skip_whitespace(&ptr);
                    
                    if (find_key(&ptr, "callsign")) {
                        char* callsign = parse_string(&ptr);
                        if (callsign) {
                            strncpy(flight->callsign, callsign, 15);
                            flight->callsign[15] = '\0';
                            free(callsign);
                        }
                    }
                    else if (find_key(&ptr, "start_x")) {
                        flight->start_x = parse_number(&ptr);
                    }
                    else if (find_key(&ptr, "start_y")) {
                        flight->start_y = parse_number(&ptr);
                    }
                    else if (find_key(&ptr, "velocity_changes")) {
                        skip_whitespace(&ptr);
                        if (expect_char(&ptr, '[')) {
                            // Count velocity changes
                            const char* temp2 = ptr;
                            int vc_count = 0;
                            int depth2 = 1;
                            while (*temp2 && depth2 > 0) {
                                if (*temp2 == '[') depth2++;
                                else if (*temp2 == ']') depth2--;
                                else if (*temp2 == '{' && depth2 == 1) vc_count++;
                                temp2++;
                            }
                            
                            flight->num_velocity_changes = vc_count;
                            flight->velocity_changes = (VelocityChange*)calloc(vc_count, sizeof(VelocityChange));
                            
                            int vc_idx = 0;
                            while (*ptr && *ptr != ']' && vc_idx < vc_count) {
                                skip_whitespace(&ptr);
                                if (!expect_char(&ptr, '{')) break;
                                
                                VelocityChange* vc = &flight->velocity_changes[vc_idx];
                                
                                while (*ptr && *ptr != '}') {
                                    skip_whitespace(&ptr);
                                    
                                    if (find_key(&ptr, "time")) {
                                        vc->time = parse_number(&ptr);
                                    }
                                    else if (find_key(&ptr, "vx")) {
                                        vc->vx = parse_number(&ptr);
                                    }
                                    else if (find_key(&ptr, "vy")) {
                                        vc->vy = parse_number(&ptr);
                                    }
                                    
                                    skip_whitespace(&ptr);
                                    if (*ptr == ',') ptr++;
                                }
                                
                                if (*ptr == '}') ptr++;
                                skip_whitespace(&ptr);
                                if (*ptr == ',') ptr++;
                                vc_idx++;
                            }
                            
                            if (*ptr == ']') ptr++;
                        }
                    }
                    
                    skip_whitespace(&ptr);
                    if (*ptr == ',') ptr++;
                }
                
                if (*ptr == '}') ptr++;
                skip_whitespace(&ptr);
                if (*ptr == ',') ptr++;
                flight_idx++;
            }
            
            if (*ptr == ']') ptr++;
        }
        
        skip_whitespace(&ptr);
        if (*ptr == ',') ptr++;
    }
    
    free(content);
    return data;
}

void free_flight_data(FlightData* data) {
    if (!data) return;
    
    for (int i = 0; i < data->num_flights; i++) {
        if (data->flights[i].velocity_changes) {
            free(data->flights[i].velocity_changes);
        }
    }
    
    if (data->flights) {
        free(data->flights);
    }
    
    free(data);
}

void print_flight_data(const FlightData* data) {
    if (!data) return;
    
    printf("Flight Data Summary:\n");
    printf("Total flights: %d\n\n", data->num_flights);
    
    for (int i = 0; i < data->num_flights; i++) {
        const FlightPath* flight = &data->flights[i];
        printf("Flight %d: %s\n", i + 1, flight->callsign);
        printf("  Start position: (%.2f, %.2f)\n", flight->start_x, flight->start_y);
        printf("  Velocity changes: %d\n", flight->num_velocity_changes);
        
        for (int j = 0; j < flight->num_velocity_changes; j++) {
            const VelocityChange* vc = &flight->velocity_changes[j];
            printf("    Time %.1fs: velocity (%.2f, %.2f) m/s\n", 
                   vc->time, vc->vx, vc->vy);
        }
        printf("\n");
    }
}
