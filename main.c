#include <stdio.h>
#include <stdlib.h>
#include "hsm_core.h"

// --- Event Signals ---
enum {
    SIG_KEY_M = 'm',
    SIG_KEY_PLUS = '+',
    SIG_KEY_MINUS = '-'
};

// --- Forward Declarations of States ---
extern State_t MainState;
extern State_t DisplayTime;
extern State_t Settings;
extern State_t SetHours;
extern State_t SetMinutes;

// --- State Handlers ---

// Main State (Root)
HSM_Status Main_Handler(Event_t *e) {
    // Root state usually ignores everything or handles system-wide events
    return STATUS_IGNORED;
}

// DisplayTime State
void DisplayTime_Entry(void) { printf("--> Entering DisplayTime: [12:00]\n"); }
void DisplayTime_Exit(void) { printf("<-- Exiting DisplayTime\n"); }

HSM_Status DisplayTime_Handler(Event_t *e) {
    switch (e->Type) {
        case SIG_KEY_M:
            printf("DisplayTime: 'M' pressed. Transitioning to Settings.\n");
            HSM_Transition(&Settings);
            return STATUS_TRANSITION;
        default:
            return STATUS_IGNORED;
    }
}

// Settings State
void Settings_Entry(void) { printf("--> Entering Settings\n"); }
void Settings_Exit(void) { printf("<-- Exiting Settings\n"); }

HSM_Status Settings_Handler(Event_t *e) {
    switch (e->Type) {
        case SIG_KEY_M:
            // 'm' in Settings goes back to DisplayTime (Parent override behavior or specific logic?)
            // Requirement: "Child 1: DisplayTime (Handles 'M' to go to Settings)"
            // Requirement: "Child 2: Settings (Handles '+' / '-' buttons)"
            // Usually 'M' toggles mode. Let's make 'M' in Settings go back to DisplayTime.
            printf("Settings: 'M' pressed. Returning to DisplayTime.\n");
            HSM_Transition(&DisplayTime);
            return STATUS_TRANSITION;
        case SIG_KEY_PLUS:
            printf("Settings: '+' pressed. Transitioning to SetHours.\n");
            HSM_Transition(&SetHours);
            return STATUS_TRANSITION;
        default:
            return STATUS_IGNORED;
    }
}

// SetHours State
void SetHours_Entry(void) { printf("--> Entering SetHours\n"); }
HSM_Status SetHours_Handler(Event_t *e) {
    switch (e->Type) {
        case SIG_KEY_M:
            printf("SetHours: 'M' pressed. Transitioning to SetMinutes.\n");
            HSM_Transition(&SetMinutes);
            return STATUS_TRANSITION;
        case SIG_KEY_PLUS:
            printf("SetHours: Increment Hours\n");
            return STATUS_HANDLED;
        case SIG_KEY_MINUS:
            printf("SetHours: Decrement Hours\n");
            return STATUS_HANDLED;
        default:
            return STATUS_IGNORED;
    }
}

// SetMinutes State
void SetMinutes_Entry(void) { printf("--> Entering SetMinutes\n"); }
HSM_Status SetMinutes_Handler(Event_t *e) {
    switch (e->Type) {
        case SIG_KEY_M:
            printf("SetMinutes: 'M' pressed. Returning to DisplayTime.\n");
            HSM_Transition(&DisplayTime);
            return STATUS_TRANSITION;
        case SIG_KEY_PLUS:
            printf("SetMinutes: Increment Minutes\n");
            return STATUS_HANDLED;
        case SIG_KEY_MINUS:
            printf("SetMinutes: Decrement Minutes\n");
            return STATUS_HANDLED;
        default:
            return STATUS_IGNORED;
    }
}

// --- State Definitions ---

State_t MainState = {
    .Name = "Main",
    .Parent = NULL,
    .Handler = Main_Handler,
    .Entry = NULL,
    .Exit = NULL
};

State_t DisplayTime = {
    .Name = "DisplayTime",
    .Parent = &MainState,
    .Handler = DisplayTime_Handler,
    .Entry = DisplayTime_Entry,
    .Exit = DisplayTime_Exit
};

State_t Settings = {
    .Name = "Settings",
    .Parent = &MainState,
    .Handler = Settings_Handler,
    .Entry = Settings_Entry,
    .Exit = Settings_Exit
};

State_t SetHours = {
    .Name = "SetHours",
    .Parent = &Settings,
    .Handler = SetHours_Handler,
    .Entry = SetHours_Entry,
    .Exit = NULL
};

State_t SetMinutes = {
    .Name = "SetMinutes",
    .Parent = &Settings,
    .Handler = SetMinutes_Handler,
    .Entry = SetMinutes_Entry,
    .Exit = NULL
};

// --- Main Loop ---

int main() {
    printf("TinyHSM Digital Watch Simulation\n");
    printf("Controls: 'm' (Mode), '+' (Inc), '-' (Dec), 'q' (Quit)\n");

    HSM_Init(&DisplayTime);

    int ch;
    while ((ch = getchar()) != 'q') {
        if (ch == '\n' || ch == '\r') continue; // Skip newlines

        Event_t e;
        e.Type = ch;
        e.Data = NULL;

        HSM_Dispatch(&e);
    }

    return 0;
}
