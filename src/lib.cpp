#include <iostream>
#include "linkedlist.h"



#include "hashset.hpp"

//#include "linkedlist.hpp"
//template <typename T>
unsigned long HashSet::prehash(int item) {

   unsigned long h = 5381;
    int c;
    while (item != 0) {
        c = item % 10;
        item /= 10;
        h = ((h << 5) + h) + c;
    }
    return h;
   /* unsigned long h = 5381;
    unsigned char *p = reinterpret_cast<unsigned char*>(&item);
    for (size_t i = 0; i < sizeof(T); i++) {
        h = ((h << 5) + h) + (*p++);
    }
    return h;*/
}

HashSet::HashSet(size_t size) {
    this->size = size;
    array = (List**)malloc(size*(sizeof(List)));
    array = new List*[size];
    for (size_t i = 0; i < size; i++) {
        array[i] = (List*)malloc(sizeof(List));
        initList(array[i]);
    }
    this->array = array;
    count = 0;
}

HashSet::~HashSet() {
    for (size_t i = 0; i < size; i++) {
        delete array[i];
    }
    delete[] array;
    
}

unsigned long HashSet::hash(int item) {
    // run item through prehash function to get initial index
    unsigned long index = prehash(item);
     // Calculate the bucket index by taking the modulus of the prehash value with the size of the hash set
  unsigned long bucket_index = index % size;

    
    return bucket_index;
}

bool HashSet::insert(int item) {
    // check if item already exists in the set
    if (contains(item)) {
        return false;
    }

    // calculate hash code for item
    unsigned long index = hash(item);

    // insert item at tail in the linked list
    insertAtTail(array[index],&item);

    // increase count and check if resize is necessary
    count++;
    /*if (count > 0.7 * size) {
        resize();
    }*/

    return true;
}

bool HashSet::remove(int item) {
    unsigned long index = hash(item);
    List* bucket = this->array[index];
    if (bucket->contains((List*)bucket,&item)) {
        for(int i=0; i<bucket->size(bucket);i++){
            if(bucket->itemAtIndex(i)==item){
                bucket->removeAtIndex(i);

            }

        }
        
        count--;
        return true;
    } else {
        return false;
    }
}

bool HashSet::contains(int item) {
    unsigned long index = hash(item);
    List* bucket = array[index];
    return bucket->contains(bucket,item);
}


size_t HashSet::len() {
    return count;
}

size_t HashSet::capacity() {
    size_t empty_buckets = 0;
    for (size_t i = 0; i < size; i++) {
        if (array[i]->size(array[i]) == 0) {
            empty_buckets++;
        }
    }

    return (empty_buckets-size*(1-0.7));
}

// Print Table. You can do this in a way that helps you implement your hash set.
void HashSet::print() {
    for (size_t i = 0; i < size; i++) {
        
        array[i]->printList(array[i]);
    }
}