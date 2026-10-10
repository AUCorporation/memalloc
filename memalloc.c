//A personal project to rewrite malloc and its variants.


#include <stddef.h>



typedef struct block{//Basic memory block.
    size_t blk_size;
    short int filled_state;
    struct block *next;
    struct block *prev;
}block;

short int head_available=1;
char heap[100000];
struct block *global_head = NULL;

block *create_head(){

    block *head=(block *)heap;

    head->blk_size=100000-sizeof(block);
    head->filled_state=0;
    head->prev=NULL;
    head->next=NULL;

    return head;
}

void *memalloc(size_t allocated_size){//malloc implementation
    if(head_available==1){
        global_head=create_head();
        head_available=0;
    }

    block *current=global_head;
    while(current != NULL){
        if(current -> filled_state == 0 && current -> blk_size >= allocated_size){
            break;
        }
        current=current->next;
    }

    if (current == NULL) return NULL;

    if(current->blk_size>=allocated_size+sizeof(block)){
        block *new_block = (block *)((char *)current + sizeof(block) + allocated_size);
        new_block->blk_size=current->blk_size-sizeof(block)-allocated_size;
        new_block->filled_state=0;
        current->blk_size=allocated_size;
        new_block->next = current->next;
        new_block->prev = current;

        if(current->next!=NULL){
        current->next->prev=new_block;
    }
        current->next=new_block;
    }
    current->filled_state = 1;

    return (void *)((char *)current + sizeof(block));




}