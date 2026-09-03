#include "mymalloc.h"
#include <stdio.h>
#include <unistd.h>

//Global pointer to track start and end of block list
static block_header *head = NULL;
static block_header *tail = NULL;

//Round total size up to the nearest multiple of 8                          
size_t align8(size_t size) {
   if(size % 8 == 0) {
    return size;
   } else{
    size_t result = ((size /8)+1)*8;
    return result;
   }
    

}

block_header *find_free_block(size_t size) {

}


block_header *request_space(size_t size) {
    void *request = sbrk(0);
    void *allocate = sbrk(size+sizeof(block_header));
    if(allocate == (void *)-1) {
        return NULL;
    }
   block_header *block = (block_header *) request;
   block-> size = size;
   block -> free = 0;
   block -> next = NULL;
   block -> prev = tail;

   if(tail !=NULL){
    tail-> next = block;
   }
   
  if(head == NULL) {
    head = block;
  }
  tail = block;
  return tail;


}


void *my_malloc(size_t size) {
    
    if(size == 0){
        return NULL;
    }
    size = align8(size);
    block_header *block;
    block = request_space(size);
    if(block == NULL) {
        return NULL;
    } 
        return (void *) (block+1);


}


void my_free(void *ptr){
    if(ptr == NULL) {
        return;
    }
    block_header *block = (block_header *)ptr -1;
    
    block ->free = 0;
    coalesce(block);
    
}

void *my_calloc(size_t num, size_t size){

}


void *my_realloc(void *ptr, size_t new_size) {

}

void split_block( block_header *block, size_t size) {
    
    size_t old_size = block->size;
    if(old_size < request_space(size) + sizeof(block_header) +8) {
        return;
    }
    
}

void coalesce( block_header *block) {
    if( block-> next !=NULL && block->next->free ==0) {
        block_header *next = block->next;
        block->size = align8(sizeof(block_header)+next->size+block->size);
        block->next = next->next;

        if(block->next != NULL) {
            block->next->prev = block;
        } else {
            tail = block;
        }
    }
    if(block->prev !=NULL && block->prev->free ==0) {
        block_header *prev = block->prev;
        block->size = align8(sizeof(block_header) +prev->size+block->size);
        block->prev = prev->prev;
    } 
    if(block->prev !=NULL) {
        block->prev->next = block;
    } else {
        tail = prev;
    }
    block = prev;
    // if(block ->prev != NULL && block->prev->free ==1 && block ->next != NULL &&block->next->free ==1) {
    //     return;

    // }

    // if(block ->prev != NULL && block->prev->free == 1 && block ->next != NULL&& block->next->free == 0) {
    //     block->size = align8(sizeof(block_header)+block->size + block->next->size);
    //     block = block->next;
    // }

    // if(block ->prev != NULL && block->prev->free == 0 &&block ->next != NULL &&  block->next->free == 1) {
    //     block->size = align8(sizeof(block_header)+block->size + block->prev->size);
    //     block->prev = block;
    // }
    // if(block ->prev != NULL && block->prev->free == 0 && block ->next != NULL && block->next->free == 0) {
    //     block->prev->size = align8(sizeof(block_header)+block->prev->size+block->size + block->next->size);
        

    // }
    
   

}


void print_heap() {
    if(head == NULL) {
        return;
    }
    block_header *it = head;
    while(it !=NULL) {
        printf("%p\n", (void *)it);
        printf("%zu\n",it->size);
        printf("%d\n",it->free);
        it = it->next;
    }
}