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
  
}

HashSet::HashSet(size_t size) {//constructor
    this->size_1 = size;
    array = (List**)malloc(size*(sizeof(List)));//malloc for List**
    array = new List*[size];
    for (size_t i = 0; i < size; i++) {
        array[i] = (List*)malloc(sizeof(List));//malloc for List*
        initList(array[i]);
    }
    this->array = array;
    count = 0;
}

HashSet::~HashSet() {//destructor
    for (size_t i = 0; i < size_1; i++) {
        delete array[i];//free List* memory
    }
    delete[] array;//free List** memory
    
}

unsigned long HashSet::hash(int item) {
    // run item through prehash function to get initial index
    unsigned long index = prehash(item);
     // Calculate the bucket index by taking the modulus of the prehash value with the size of the hash set
  unsigned long bucket_index = index % size_1;

    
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
    
    //recalculate the load factor
    lf = count/size_1;

    return true;
}

bool HashSet::remove(int item) {
    unsigned long index = hash(item);
    //List* bucket = array[index];
    if (contains_1(array[index],&item)) {//check whether the linkedlist contains the item
        for(int i=0; i<size(array[index]);i++){//walk through the linekdlist
            if(itemAtIndex(array[index],i)==&item){
                removeAtIndex(array[index],i);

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
    //List* bucket = array[index];
    return contains_1(array[index],&item);
}


size_t HashSet::len() {// return number of items
    return count;
}

size_t HashSet::capacity() {
    size_t empty_buckets = 0;
    for (size_t i = 0; i < size_1; i++) {
        if (size(array[i]) == 0) {
            empty_buckets++;
        }
    }

    return (empty_buckets-size_1*(1-0.7));// return the number of the empty bucket before reallocating with threshold of 70 for resize
}

// Print Table. You can do this in a way that helps you implement your hash set.
void HashSet::print() {
    for (size_t i = 0; i < size_1; i++) {
        
        printList(array[i]);
    }
}