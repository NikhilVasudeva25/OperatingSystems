/**
    @file map.c
    @author Nikhil Vasudeva (nvasude4)
    The map.c file is used to define the Map struct and its behaviors. The Map struct
    is designed in a trie format and contains the exact same functionality as a normal Map, where values
    are stored with their respective keys. Values in keys can be added, removed, set, and retrieved.
*/
#include "map.h"
#include <stdlib.h>

#include "value.h"

/** Lowest-numbered symbol ina  key. */
#define FIRST_SYM '!'

/** Number of possible symbols in a key. */
#define SYM_COUNT ( '~' - '!' + 1 )

/** Used for stack size buffer in freeMap. I designed that function using a stack */
#define STACKDEPTHBUFFER 1024

/** Short name for the node used to build this tree. */
typedef struct NodeStruct Node;

/** Node in the trie data structure. */
struct NodeStruct {
    /** If the substring to the root of the tree up to this node is a
        key, this is the value that goes with it. */
    Value *val;
    
    /** Array of pointers to child nodes. */
    Node *child[ SYM_COUNT ];
};

/** Representation of a trie implementation of a map. */
struct MapStruct {
    /** Root node of this tree. */
    Node *root;
    /** Size of map */
    int size;
};

/** 
    This function is responsible for making an empty map.
    @return pointer to a new map representation.
*/
Map *makeMap() 
{
    // Allocate memory dynamically for Map
    Map *m = (Map *)malloc(sizeof(Map));
    // Allocate memory dynamically for Node
    Node *node = (Node *)malloc(sizeof(Node));
    // Set value of the node to NULL for initialization
    node->val = NULL; 
    for (int i = 0; i < SYM_COUNT; ++i) {
        node->child[i] = NULL;  // Initialize all child pointers to NULL.
    }
    m->root = node;
    // Start size is 0
    m->size = 0;
    return m;
}

/**
  This function is responsible for returning the number of key/value pairs in the map
  @param m A pointer to the map
  @return size of map
*/
int mapSize(Map *m) 
{
    // Return size of map
    return m->size;
}

/** 
    Add a new key / value pair to the map, or replace the value
    associeted with the given key.  The map will take ownership of the
    given value object, but the key is still owned by the caller.
    @param m Map to add a key/value pair to.
    @param key Key to add to map.
    @param val Value to associate with the key.
*/
void mapSet(Map *m, const char *key, Value *val) 
{
    Node *current = m->root;
    // Go through each character in the key
    while (*key) {
        // Index in child array 
        int index = *key - FIRST_SYM; 
        if (current->child[index] == NULL) {
            // Allocate memory for node dynamically
            Node *node = (Node *)malloc(sizeof(Node));
            node->val = NULL;
            // Make all child pointers NULL
            for (int i = 0; i < SYM_COUNT; ++i) {
                node->child[i] = NULL;
            }
            // Make a node if it does not exist
            current->child[index] = node;
        }
        current = current->child[index];
        // Iterate to next character
        key++;
    }
    // If the key already exists
    if (current->val != NULL) {
        // Free previous value
        current->val->destroy(current->val);
        // Reduce map size
        m->size--;
    }
    // Set the val of current to val
    current->val = val;
    // Increase size if new key/val has been added
    m->size++;
}

/** 
    Return the value associated with the given key. The returned Value
    is still owned by the map.  The caller can use it but shouldn't free it.
    @param m Map to query.
    @param key Key to look for in the map.
    @return Value associated with the given key, or NULL if the key
    isn't in the map.
*/
Value *mapGet(Map *m, const char *key) 
{
  // Initialiaze temp node to root
  Node *temp = m->root;
  // Iterate through characters in the key
  while (*key) {
      // Find index in child array
      int index = *key - FIRST_SYM;
      // If invalid characters
      if (index >= SYM_COUNT || temp->child[index] == NULL) {
          return NULL;
      }
      // Go to child with specific index
      temp = temp->child[index];
      key++; 
  }
  return temp->val; 
}

/** 
    Remove a key / value pair from the given map.
    @param m Map to remove a key from
    @param key Key to look for and remove in the map.
    @return true if the key was successfully removed (i.e., it was in
    the map)
*/
bool mapRemove(Map *m, const char *key) 
{
    Node *temp = m->root;
    // Iterate through characters in key
    while (*key) {
        // Find index in children array
        int index = *key - FIRST_SYM;
        // If key does not exist
        if (index >= SYM_COUNT || temp->child[index] == NULL) {
            return false; 
        }
        // Go to correct child in array
        temp = temp->child[index];
        key++;
    }
    // If there exists a value at this node
    if (temp->val != NULL) {
        // Free value
        temp->val->destroy(temp->val);
        temp->val = NULL;
        // Decrease map size by 1
        m->size--;
    }
    return true;
}

/** 
    Free all the memory used to store a map, including all the
    memory in its key/value pairs.
    @param m The map to free.
*/
void freeMap(Map *m) 
{
    // Stack for nodes to process
    Node *stack[STACKDEPTHBUFFER];
    int idx = -1;
    // Start with the root node
    if (m->root != NULL) {
        idx++;
        stack[idx] = m->root;
    }
    // Go through each node in stack
    while (idx != -1) {
        // POP a node from the stack
        Node *current = stack[idx];
        idx = idx - 1;
        // Go through all children
        for (int i = 0; i < SYM_COUNT; i++) {
            if (current->child[i] != NULL) {
                idx++;
                stack[idx] = current->child[i];
            }
        }
        // Free the value if exists in node
        if (current->val != NULL) {
            current->val->destroy(current->val);
        }
        // Free node
        free(current);
    }
    // Free map
    free(m);
}

