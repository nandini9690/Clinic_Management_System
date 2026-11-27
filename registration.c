#include "patient.h"

static Patient* master_head = NULL;

Patient* register_patient(int id, const char* name, int age, const char* symptoms, int severity) {
    Patient* new_p = (Patient*)malloc(sizeof(Patient));
    new_p->id = id;
    strncpy(new_p->name, name, 63);
    new_p->age = age;
    strncpy(new_p->symptoms, symptoms, 127);
    new_p->severity = severity;
    strcpy(new_p->diagnosis, "Pending");
    
    // O(1) Insertion at head of Master Linked List
    new_p->next = master_head;
    master_head = new_p;

    // Index in Hash Table (Member 5)
    hash_insert(new_p);

    // Route to Priority Heap or Normal Queue (Members 2 & 3)
    if (severity >= 6) {
        insert_emergency(new_p);
    } else {
        enqueue_normal(new_p);
    }
    return new_p;
}

Patient* get_all_patients() {
    return master_head;
}