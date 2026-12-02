/*
  The queue.h based implementation of linked list of threads
  by Mark Bartish
 */

#ifndef _THREAD_SLIST_H_
#define _THREAD_SLIST_H_
#include "queue.h"
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

typedef pthread_t thr_handle_t;

typedef struct node
{
    thr_handle_t      node_element;
    STAILQ_ENTRY(node) nodes;
} node_t;

// This typedef creates a head_t that makes it easy for us to pass pointers to
// head_t without the compiler complaining.
typedef STAILQ_HEAD(head_s, node) head_t;



void thread_slist_init();

void thread_slist_destroy();

void thread_slist_add(thr_handle_t thr_handle);

bool thread_slist_first(thr_handle_t *thr_handle);

node_t * thread_slist_find_first(thr_handle_t thr_handle);

void thread_slist_remove(thr_handle_t thr_handle);

size_t thread_slist_size();

#endif //_THREAD_SLIST_H_
