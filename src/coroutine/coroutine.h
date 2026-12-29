#pragma once

#include "justcstd.h"
#include "core.h"

typedef enum {
    Coroutine_Yield = 0,    // yield execution for the next
    Coroutine_Suspend,      // suspend coroutine until it is resumed from outside
    Coroutine_End,          // end and remove the coroutine from execution
} CoroutineControl;

typedef CoroutineControl (*CoroutineFn)(void* state, void* data);

typedef struct {
    bool suspended;
    CoroutineFn fn;
    void* state; // internal state within fn
    void* data; // outside state
} Coroutine;

Coroutine make_coroutine(CoroutineFn fn, void* state, void* data);

// typeof is not standart until c23
// __typeof__ is implemented in gcc, clang and msvc
#define alloc_make_coroutine(coroutine, fn, state_val, data_val) \
    do { \
        __typeof__((state_val))* alloc_make_coroutine__state = std_malloc(sizeof((state_val))); \
        *alloc_make_coroutine__state = (state_val); \
        __typeof__((data_val))* alloc_make_coroutine__data = std_malloc(sizeof((data_val))); \
        *alloc_make_coroutine__data = (data_val); \
        (coroutine) = make_coroutine((fn), alloc_make_coroutine__state, alloc_make_coroutine__data); \
    } while(0)

typedef struct {
    usize count;
    usize capacity;
    Coroutine* coroutines;
} CoroutineList;

// single threaded
typedef struct {
    CoroutineList coroutine_list;
} CoroutineExecutor;

bool add_coroutine(CoroutineExecutor* executor, Coroutine coroutine);
bool remove_coroutine(CoroutineExecutor* executor, Coroutine coroutine);
bool suspend_coroutine(CoroutineExecutor* executor, Coroutine coroutine);
bool resume_coroutine(CoroutineExecutor* executor, Coroutine coroutine);

void execute_coroutines(CoroutineExecutor* executor);
