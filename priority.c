#include "patient.h"

#define MAX_HEAP 100
static Patient* heap[MAX_HEAP];
static int heap_size = 0;

static void swap(int i, int j) {
    Patient* t = heap[i];
    heap[i] = heap[j];
    heap[j] = t;
}

// Heapify Up: O(log n)
void insert_emergency(Patient* p) {
    if (heap_size >= MAX_HEAP) return;
    int i = heap_size++;
    heap[i] = p;
    while (i != 0 && heap[(i - 1) / 2]->severity < heap[i]->severity) {
        swap(i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

// Heapify Down: O(log n)
static void max_heapify(int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap_size && heap[left]->severity > heap[largest]->severity)
        largest = left;
    if (right < heap_size && heap[right]->severity > heap[largest]->severity)
        largest = right;

    if (largest != i) {
        swap(i, largest);
        max_heapify(largest);
    }
}

Patient* extract_max_emergency() {
    if (heap_size <= 0) return NULL;
    Patient* root = heap[0];
    heap[0] = heap[--heap_size];
    max_heapify(0);
    return root;
}

void get_emergency_heap_json(char* buffer) {
    strcpy(buffer, "[");
    char item[256];
    for (int i = 0; i < heap_size; i++) {
        snprintf(item, sizeof(item), "{\"id\":%d,\"name\":\"%s\",\"severity\":%d}%s",
                 heap[i]->id, heap[i]->name, heap[i]->severity,
                 (i < heap_size - 1) ? "," : "");
        strcat(buffer, item);
    }
    strcat(buffer, "]");
}