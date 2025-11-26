#ifndef HSM_CORE_H
#define HSM_CORE_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

// --- Type Definitions ---

typedef struct State_t State_t;
typedef struct Event_t Event_t;

// Return codes for state handlers
typedef enum {
    STATUS_HANDLED,
    STATUS_IGNORED,
    STATUS_TRANSITION
} HSM_Status;

// Event structure
struct Event_t {
    int Type;       // Event signal (user-defined enum)
    void *Data;     // Optional data payload
};

// State handler function pointer type
typedef HSM_Status (*HSM_Handler)(Event_t *e);
// Entry/Exit action function pointer type
typedef void (*HSM_Action)(void);

// State structure
struct State_t {
    const char *Name;       // For debugging
    State_t *Parent;        // Pointer to parent state (NULL if root)
    HSM_Handler Handler;    // The state's event handler function
    HSM_Action Entry;       // Executed on entry (optional)
    HSM_Action Exit;        // Executed on exit (optional)
};

// --- Macros ---

#define HSM_DEBUG_PRINT(fmt, ...) printf("[HSM] " fmt "\n", ##__VA_ARGS__)

// --- API Prototypes ---

/**
 * @brief Initializes the HSM with a starting state.
 * @param initial Pointer to the initial state.
 */
void HSM_Init(State_t *initial);

/**
 * @brief Dispatches an event to the current state.
 *        Bubbles up the hierarchy if ignored.
 * @param e Pointer to the event to dispatch.
 */
void HSM_Dispatch(Event_t *e);

/**
 * @brief Transitions to a new state.
 *        Executes Exit of current and Entry of next.
 * @param nextState Pointer to the target state.
 */
void HSM_Transition(State_t *nextState);

#endif // HSM_CORE_H
