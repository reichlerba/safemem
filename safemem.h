// (C) Benjamin Reichler, December 2026

#ifndef SAFEMEM_H
#define SAFEMEM_H

#include <stdlib.h>
#include <stddef.h>

/*
===============================================================================
CONFIGURATION - Change to update debugging and malloc behavior.
===============================================================================
*/

#ifndef DEBUG
// 0 for standard (quicker).
// 1 for printing every call to malloc() to stdout (verbose).
#define DEBUG 1
#endif

#ifndef WARNINGS
// 0 for no printing warnings.
// 1 for printing warnings to stdout.
// If DEBUG, automatically sets to 1 regardless of this value.
#define WARNINGS 1
#endif


/*
===============================================================================
IMPLEMENTATION - Do not edit the below implementation behavior.
===============================================================================
*/

// Enable malloc tracking via malloc override.

/**
 * Allocate `size` bytes of memory.
 * Tracked by safemem.
 */
#define malloc(size)    mallocTracker((size), __FILE__, __LINE__)
/**
 * Free a block allocated by `malloc`.
 * Tracked by safemem.
 */
#define free(ptr)       freeTracker((ptr), __FILE__, __LINE__)

#if DEBUG
    // WARNINGS is required when DEBUG on.
    #undef WARNINGS
    #define WARNINGS 1
#endif

/*
===============================================================================
API - Public functions for tracking and memory allocation.
===============================================================================
*/

/**
 * @brief Safely malloc and track memory allocations.
 * 
 * Adds safety over regular calls to malloc and helps to identify memory leaks.
 * If DEBUG, prints warnings and allocations to stdout.
 * Always prints an error message to stdout when encountered, and returns NULL.
 * 
 * @param size Number of bytes to allocate.
 * @param caller_file Name of the file calling this function (__FILE__).
 * @param line Line number where this function is being called (__LINE__).
 * @return Pointer to allocated memory on success, or NULL on failure.
 */
void* mallocTracker(size_t size, const char* caller_file, int line);

// Frees memory allocated by mallocTracker.
void freeTracker(void* ptr, const char* caller_file, int line);


// Get string with debugging data about heap memory allocations.
// The returned string is allocated with mallocTracker() and must be freed.
char* createHeapMemoryStateStr(void);

// Put string with debugging data about heap memory allocations into text.
// Returns text (same as first argument).
void putHeapMemoryStateStr(char* text, size_t length);

// Prints a call to getHeapMemoryStateStr() and a newline to stdout.
void printHeapMemoryState(void);

// Returns the total number of allocated heap chunks (mallocs - frees).
size_t getMallocCount(void);

// Returns the total number of bytes currently allocated on the heap.
size_t getBytesOnHeap(void);


// Returns pointer to a copy of `string` on the heap.
// The returned string is allocated using `mallocTracker`
// and must be freed.
char* heapstr(char* string);


#endif // SAFEMEM_H
