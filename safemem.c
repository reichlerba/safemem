// (C) Benjamin Reichler, December 2026

#include "safemem.h"

#include <string.h>
#include <stdio.h>
#include <stdint.h>

// In this file, calls to malloc and free should actually go to stdio.h
#undef malloc
#undef free

// Counts calls to mallocTracker.
static size_t malloc_count = 0;
// Counts total bytes currently allocated on heap.
static size_t bytes_on_heap = 0;

void* mallocTracker(size_t size, const char* caller_file, int line) {

    if(WARNINGS) {
        if(size < 1) {
            // size == 0
            (void)printf(
                "Warning from '%s' on line %d: "
                "mallocTracker called with size %zu.\n",
                caller_file, line, size
            );
        }
        if(size > SIZE_MAX / 2) {
            (void)printf(
                "Warning from '%s' on line %d: "
                "mallocTracker called with size %zu, which may have been "
                "caused by casting an int to a size_t.\n", 
                caller_file, line, size
            );
        }
    }

    if(size > SIZE_MAX - sizeof(size_t)) {
        // Allocation too big to also include size metadata.
        (void)printf(
            "ERROR from '%s' on line %d: "
            "mallocTracker could not allocate %zu bytes (too many).\n",
            caller_file, line, size
        );
        return NULL;
    }

    size_t total_chunk_size = size + sizeof(size_t);
    void* mem = malloc(total_chunk_size);

    if(mem == NULL) {
        (void)printf(
            "ERROR from '%s' on line %d: "
            "Call to malloc(%zu) has returned NULL.\n",
            caller_file, line, size
        );
        return NULL;
    }

    *(size_t *)mem = size; // Start of mem includes size metadata

    malloc_count++;
    bytes_on_heap += total_chunk_size;

    void* user_ptr = (char *)mem + (total_chunk_size - size);

    if(DEBUG) {
        (void)printf(
            "DEBUG from '%s' on line %d: "
            "malloc(%zu) allocated total of %zu bytes. "
            "Now malloc_count = %zu and bytes_on_heap = %zu."
            " Returning %p.\n",
            caller_file, line, 
            size, total_chunk_size, 
            malloc_count, bytes_on_heap,
            user_ptr
        );
    }

    return user_ptr;
}

void freeTracker(void* ptr, const char* caller_file, int line) {
    if(ptr == NULL) {
        if(WARNINGS) {
            (void)printf(
                "Warning from '%s' on line %d: "
                "Call to free(NULL).\n",
                caller_file, line
            );
        }
        return;
    }

    void* mem = (char *)ptr - sizeof(size_t);
    malloc_count--;
    bytes_on_heap -= (*(size_t *)mem + sizeof(size_t));
    free(mem);

    if(DEBUG) {
        (void)printf(
            "DEBUG from '%s' on line %d: "
            "After free(%p), malloc_count = %zu and bytes_on_heap = %zu.\n",
            caller_file, line, 
            ptr, malloc_count, bytes_on_heap
        );
    }
}

char* createHeapMemoryStateStr(void) {
    char text[512];
    (void)snprintf(
        text, 
        sizeof(text), 
        "There are %zu bytes on the heap allocated over %zu mallocs.", 
        bytes_on_heap, malloc_count
    );
    return heapstr(text);
}

void putHeapMemoryStateStr(char* text, size_t length) {
    int written = snprintf(
        text, 
        length, 
        "There are %zu bytes on the heap allocated over %zu mallocs.", 
        bytes_on_heap, malloc_count
    );
    if(WARNINGS) {
        if(written < 0) {
            (void)printf(
                "Warning: "
                "snprintf(%p, %zu, memory_state_str) "
                "encountered an encoding error.\n",
                text, length
            );
        } else if((size_t)written >= sizeof(text)) {
            (void)printf(
                "Warning: "
                "snprintf(%p, %zu, memory_state_str) "
                "truncated the output; buffer length not long enough.\n",
                text, length
            );
        }
    }
}

void printHeapMemoryState(void) {
    char text[1024];
    putHeapMemoryStateStr(text, sizeof(text));
    printf("%s\n", text);
}

size_t getMallocCount(void) {
    return malloc_count;
}

size_t getBytesOnHeap(void) {
    return bytes_on_heap;
}

char* heapstr(char* string) {
    // strlen(string) + 1 int overflows if strlen(string) == SIZE_MAX
    if(strlen(string) == SIZE_MAX) {
        // Detected attempt to malloc(0) then overwrite other chunks with strcpy
        printf(
            "ERROR calling heapstr(\"%s\"): "
            "String too long to fit in buffer.\n",
            string
        );
        return NULL;
    }

    char* string_heap = mallocTracker(strlen(string) + 1, __FILE__, __LINE__);

    if(string_heap == NULL) {
        return NULL;
    }

    return strcpy(string_heap, string); // Returns string_heap
}
