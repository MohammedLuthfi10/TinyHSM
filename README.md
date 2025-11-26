# TinyHSM

A lightweight, generic Hierarchical State Machine (HSM) framework in C.

## Features
- **State Nesting**: Supports Parent/Child state relationships.
- **Event Bubbling**: Unhandled events automatically bubble up to the parent state.
- **Transitions**: Automatic execution of Exit (old state) and Entry (new state) actions.
- **Lightweight**: Minimal overhead, suitable for embedded systems.

## Event Bubbling Flow

```
Event: 'X'
   |
   v
+---------------------+
|     Parent State    | <--- (2) Event Bubbles Up if Ignored
|   (Handles 'X'?)    |
+---------------------+
           ^
           |
+---------------------+
|     Child State     | <--- (1) Event Dispatched Here
|   (Handles 'X'?)    |
+---------------------+
```

## Integration Guide

### How to Add a New State

1. **Define the State Struct**:
   Create a `State_t` instance defining the name, parent, handler, and optional entry/exit actions.

2. **Implement the Handler**:
   Create a function matching the `HSM_Handler` signature. Handle events and return `STATUS_HANDLED`, `STATUS_IGNORED`, or `STATUS_TRANSITION`.

### Template Code

```c
#include "hsm_core.h"

// Forward Declaration
extern State_t MyState;

// Handler
HSM_Status MyState_Handler(Event_t *e) {
    switch (e->Type) {
        case MY_CUSTOM_EVENT:
            // Handle event
            return STATUS_HANDLED;
        default:
            // Bubble up
            return STATUS_IGNORED;
    }
}

// State Definition
State_t MyState = {
    .Name = "MyState",
    .Parent = &ParentState, // or NULL if root
    .Handler = MyState_Handler,
    .Entry = NULL, // Optional
    .Exit = NULL   // Optional
};
```

## Building and Running

To compile the Digital Watch example:

```bash
gcc main.c hsm_core.c -o watch
./watch
```
