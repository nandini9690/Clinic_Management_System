#ifndef PATIENT_H
#define PATIENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 50

typedef struct Patient {
    int id;
    char name[64];
    int age;
    char symptoms[128];
    int severity; // 1-5: Normal, 6-10: Emergency
    char diagnosis[128];
    struct Patient* next; // Used by Linked List, Queue, Stack, and Hash Chaining
} Patient;

// Member 1: Registration (Singly Linked List)
Patient* register_patient(int id, const char* name, int age, const char* symptoms, int severity);
Patient* get_all_patients();

// Member 2: Normal Queue (FIFO)
void enqueue_normal(Patient* p);
Patient* dequeue_normal();
void get_normal_queue_json(char* buffer);

// Member 3: Priority Queue (Max-Heap)
void insert_emergency(Patient* p);
Patient* extract_max_emergency();
void get_emergency_heap_json(char* buffer);

// Member 4: Doctor Consultation
Patient* call_next_patient();
void complete_consultation(Patient* p, const char* diagnosis);

// Member 5: Search & Retrieval (Hash Table)
void hash_insert(Patient* p);
Patient* hash_search(int id);

// Member 6: Consultation History (LIFO Stack)
void push_history(Patient* p);
void get_history_json(char* buffer);

#endif