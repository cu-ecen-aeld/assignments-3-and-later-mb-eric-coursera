#include "thread_slist.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>


static  bool   slist_inited = false;
static  head_t head = { 0 };



static void free_slist()
{
    node_t *e = NULL;
    while (!STAILQ_EMPTY(&head)){
        e = STAILQ_FIRST(&head);
        STAILQ_REMOVE_HEAD(&head, nodes);
        free(e);
        e = NULL;
    }
}


void thread_slist_init(){
    if (slist_inited == false){
        STAILQ_INIT(&head);
    }
    slist_inited = true;
}

void thread_slist_destroy(){
    free_slist();
    slist_inited = false;
}

void thread_slist_add(thr_handle_t thr_handle){
    if (slist_inited == false){
        return;
    }
    node_t *last = NULL;
    node_t *e    = malloc(sizeof(node_t));
    if (e == NULL){
        fprintf(stderr, "malloc failed");
        exit(EXIT_FAILURE);
    }
    e->node_element = thr_handle;
    if (last == NULL){
        STAILQ_INSERT_HEAD(&head, e, nodes);
        last = e;
    }
    else{
        STAILQ_INSERT_TAIL(&head, e, nodes);
        last = e;
    }
    e = NULL;
}

bool thread_slist_first(thr_handle_t *thr_handle){
    node_t *e = STAILQ_FIRST(&head);
    if (e != NULL){
        *thr_handle = e->node_element;
        return true;
    }
    return false;
}

node_t * thread_slist_find_first(thr_handle_t thr_handle){
    node_t *e      = NULL;
    node_t *result = NULL;
    STAILQ_FOREACH(e, &head, nodes){
        if (e->node_element == thr_handle){
            result = e;
            break;
        }
    }
    
    return result;
}

void thread_slist_remove(thr_handle_t thr_handle){
    node_t *e = thread_slist_find_first(thr_handle);
    if (e != NULL){
        STAILQ_REMOVE(&head, e, node, nodes);
    }
        
}

size_t thread_slist_size(){
    node_t *e      = NULL;
    size_t  result = 0;
    
    STAILQ_FOREACH(e, &head, nodes){
        result++;
    }
    return result;
}

