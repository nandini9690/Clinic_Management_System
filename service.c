#include "patient.h"

static Patient* current_patient = NULL;

Patient* call_next_patient() {
    // Priority Rule: Always check Emergency Max-Heap first
    current_patient = extract_max_emergency();
    if (!current_patient) {
        current_patient = dequeue_normal();
    }
    return current_patient;
}

void complete_consultation(Patient* p, const char* diagnosis) {
    if (!p) return;
    strncpy(p->diagnosis, diagnosis, 127);
    push_history(p); // Push to LIFO Stack (Member 6)
    current_patient = NULL;
}