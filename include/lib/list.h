#ifndef LIST_H
#define LIST_H

/* Wanted to make a general circular doubly linked list class to clean up current implementations
 * in the scheduler and memory manager. */

/* The main list object that is used for the list. */
typedef struct list_head_t {
	struct list_head_t *next, *prev;
} list_head;


/* Initialize the head of a list. */
static inline void init_list_head(list_head* head) {
	head -> next = head;
	head -> prev = head;
}

/* Add a node between two previously known nodes (stealing from linux). */
static inline void __list_add(list_head* new, list_head* prev, list_head* next) {
	new -> next = next;
	new -> prev = prev;
	next -> prev = new;
	prev -> next = new;
}

/* Add a node to the linked list, immediately after start. */
static inline void list_add(list_head* new, list_head* head) {
	__list_add(new, head, head -> next);
}

/* Add a node to the tail of the linked list. */
static inline void list_add_tail(list_head* new, list_head* head) {
	__list_add(new, head -> prev, head);
}

/* Delete an entry from the list by making entries point at each other. */
static inline void __list_del(list_head* prev, list_head* next) {
	prev -> next = next;
	next -> prev = prev;
}

/* Delete an entry from list. */
static inline void list_del(list_head* entry) {
	__list_del(entry -> prev, entry -> next);
}

#endif
