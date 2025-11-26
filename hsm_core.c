#include "hsm_core.h"

// Internal state variable to track the current active state
static State_t *CurrentState = NULL;

void HSM_Init(State_t *initial) {
    CurrentState = initial;
    if (CurrentState && CurrentState->Entry) {
        CurrentState->Entry();
    }
}

void HSM_Dispatch(Event_t *e) {
    State_t *s = CurrentState;
    HSM_Status status;

    while (s != NULL) {
        // Call the handler for the current state in the chain
        status = s->Handler(e);

        if (status == STATUS_HANDLED) {
            // Event was handled, stop bubbling
            return;
        } else if (status == STATUS_TRANSITION) {
            // Transition happened, stop bubbling
            // The transition function itself updates CurrentState
            return;
        } else if (status == STATUS_IGNORED) {
            // Event ignored, bubble up to parent
            HSM_DEBUG_PRINT("State [%s] ignored event [%d], bubbling to [%s]", 
                            s->Name, e->Type, (s->Parent ? s->Parent->Name : "NULL"));
            s = s->Parent;
        }
    }
}

void HSM_Transition(State_t *nextState) {
    // 1. Execute Exit action of the old state
    if (CurrentState && CurrentState->Exit) {
        CurrentState->Exit();
    }

    // 2. Update current state
    CurrentState = nextState;

    // 3. Execute Entry action of the new state
    if (CurrentState && CurrentState->Entry) {
        CurrentState->Entry();
    }
}
