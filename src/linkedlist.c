#include <stdio.h>
#include <stdlib.h>
#include "linkedlist.h"
#include <stdbool.h>

//Initialize List
void initList(List * lp) {
	lp->head = NULL;
	lp->tail = NULL;
}

//Create node and return reference of it.
Node* createNode(void* item) {
	Node* nNode;

	nNode = (Node *) malloc(sizeof(Node));
	if (nNode == NULL) {
		return NULL;
	}

	nNode->item = item;
	nNode->next = NULL;

	return nNode;
}


//Add new item at the end of list.
int insertAtTail(List * lp, void* item) {
	Node* node;
	node = createNode((void*)item);
	if (node == NULL) {
		return 1;
	}

	//if list is empty.
	if(lp->head == NULL) {
		lp->head = node;
		lp->tail = node;
	} else {
		lp->tail->next  = node;
		lp->tail 	= lp->tail->next;
	}	
	return 0;	
}


//Add new item at beginning of the list.
int insertAtHead(List* lp, void* item) {
	Node* node;
	node = createNode(item);
	if (node == NULL) {
		return 1;
	}


	//if list is empty.
	if(lp->head == NULL) {
		lp->head = node;
		lp->tail = node;
	} else {
		node->next 	= lp->head;
		lp->head 	= node;
	}		
	return 0;
}

//Add new item at beginning of the list.
int insertAtIndex(List * list, int index, void* item) {
	Node* to_insert;
	to_insert = createNode(item);//create the node
	if (to_insert == NULL) {//make sure new node is not NULL
		return 0;
	}

	int i = 0;
	Node* prev;
	Node* node = list->head;//set node to head
	while (node != NULL) {//loop through the lists
		if (i == index) {
			prev->next = to_insert;
			to_insert->next = node;
			return 0;
		} else if (i > index) {
			return 0;
		} else {
			i++;
			prev = node;
			node = node->next;
		}
	}	
	return	0; 
}

void* removeAtIndex(List* list_pointer, int index){
	if(index<0){// invalid index
		return NULL;
	}
	if (index==0){
		
		return removeHead(list_pointer);
	}
	Node* currentNode = list_pointer->head;// set current to be head
	
	Node* previousNode = NULL;
	int i=0;
	
	while(i<index){// walk through list
		if (currentNode == NULL) {
            return NULL;
    }
		
		previousNode = currentNode;
		currentNode = (Node*)currentNode->next;
		i++;

	}
	if (currentNode == NULL) {
            return NULL;
    }
}

//Delete item from Start of list.
void* removeHead(List * lp) {
	void* item;

	if(lp->head == NULL) {	
		// List is Empty	
		return NULL;
	} else {
		item = lp->head->item;
		Node* old_head = lp->head;
		lp->head = lp->head->next;	
		free(old_head);	//free unused memory
	}	
	return item;
}

//Delete item from the end of list.
void* removeTail(List * lp) {
	Node * temp;
	int i = 0;

	void* item;

	if(lp->tail == NULL) {	
		// List is Empty	
		return NULL;
	}
	else {
		temp = lp->head;

		// Iterate to the end of the list
		while(temp->next != lp->tail) { 
			temp = temp->next;
		}

		item = lp->tail->item;

		Node* old_tail = lp->tail;
		lp->tail = temp;
		lp->tail->next = NULL;	
		free(old_tail);	
	}	
	return item;
}

void* itemAtIndex(List* list, int index) {
	int i = 0;
	Node* node = list->head;// set the node to head
	while (node != NULL) {//loop through the list
		if (i == index) {
			return node->item;
		} else if (i > index) {
			return NULL;
		} else {
			i++;
			node = node->next;
		}
	}
}

void printList(List* list) {
	Node* node;

  // Handle an empty node. Just print a message.
	if(list->head == NULL) {
		printf("\nEmpty List");
		return;
	}
	
  // Start with the head.
	node = (Node*) list->head;

	printf("\nList: \n\n\t"); 
	while(node != NULL) {
		printf("[ %x ]", node->item);

    // Move to the next node
		node = (Node*) node->next;

		if(node !=NULL) {
			printf("-->");
    }
	}
	printf("\n\n");
}

bool contains_1(List* list_pointer, void* item){
	Node* currentNode = list_pointer->head;// set current to be head
	while(currentNode!=NULL){
		if(*(char*)currentNode->item == *(char*)item){// Node is found
			return true;
		}
		currentNode = (Node*)currentNode->next;
	}
	return false;

}

// Returns the size of the list, measured in nodes.
int size(List* list_pointer){
	int size = 0;
	Node* currentNode = list_pointer->head;//set current to be head
	while(currentNode!=NULL){
		size++;// increment size
		currentNode = (Node*)currentNode->next;
	}
	return size;

}
