//A personal project to rewrite malloc and its variants.


typedef struct block{//Basic memory block.
    int blk_size;
    short int filled_state;
    int size_left;
    struct block *next;
    struct block *prev;
}block;

