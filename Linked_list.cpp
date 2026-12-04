/*
 * Program: Singly linked list with insertion and deletion (C++)
 *
 * What this program does:
 *   It builds a singly linked list of integers and shows how to:
 *     - add a node at the beginning
 *     - add a node at the end
 *     - add a node at a specific position
 *     - delete a node at a specific position
 *
 * What a linked list is:
 *   A linked list is a chain of nodes. Each node stores:
 *     1. data - the value (an integer here)
 *     2. link - the memory address of the NEXT node
 *   The last node's link is nullptr, which marks the end of the list.
 *   A pointer called "head" holds the address of the first node. If you know
 *   the head, you can reach every other node by following the links.
 *   If head is nullptr, the list is empty.
 *
 *   Example list of 10, 45, 98:
 *       head -> [10 | *]--> [45 | *]--> [98 | nullptr]
 *
 * Why use a linked list instead of an array?
 *   Nodes do not have to sit next to each other in memory, and the list can
 *   grow or shrink while the program runs. Inserting or deleting only
 *   changes a few links, whereas an array has to shift its elements.
 *
 * Positions:
 *   Positions start from 0, like array indexes. Position 0 is the first node,
 *   position 1 is the second node, and so on.
 *
 * Memory:
 *   Every node is created with "new" and must be released with "delete"
 *   when it is no longer needed, otherwise the memory is leaked.
 */

#include <iostream>
using namespace std;

// The blueprint (structure) for one node of the linked list
struct Node {
    int data;       // The value stored in this node
    Node* link;     // Address of the next node (nullptr if this is the last node)
};

/* add_at_beginning: inserts a new node at the front of the list.
 * Steps:
 *   1. Create a new node and store the data in it.
 *   2. Make the new node point to the current first node (head).
 *   3. Return the new node, because it is now the first node.
 * This also works when the list is empty: head is nullptr, so the new node's
 * link becomes nullptr and it is the only node.
 * Returns the new head of the list. */
Node* add_at_beginning(Node* head, int data) {
    Node* ptr = new Node;   // Create a new node
    ptr->data = data;       // Store the value in it
    ptr->link = head;       // The new node now points to the old first node
    return ptr;             // The new node is the new head of the list
}

/* add_at_end: inserts a new node at the back of the list.
 * Steps:
 *   1. Create a new node whose link is nullptr (it will be the last node).
 *   2. If the list is empty, the new node becomes the head.
 *   3. Otherwise walk to the last node and make its link point to the new node.
 * Returns the head of the list. */
Node* add_at_end(Node* head, int data) {
    Node* ptr = new Node;   // Create a new node
    ptr->data = data;
    ptr->link = nullptr;    // It will be the last node, so it points to nothing

    if (head == nullptr) {  // The list is empty
        head = ptr;         // The new node becomes the first (and only) node
    } else {
        Node* current = head;           // Start traversing from the first node
        while (current->link != nullptr) {
            current = current->link;    // Move forward until current is the LAST node
        }
        current->link = ptr;            // The old last node now points to the new node
    }
    return head;
}

/* add_at_position: inserts a new node so that it ends up at the given position.
 * Steps:
 *   1. If the position is 0, insert at the beginning.
 *   2. Otherwise walk to the node just BEFORE the wanted position
 *      (position - 1), because that node's link must be changed.
 *   3. Make the new node point to what that node pointed to, then make that
 *      node point to the new node. This order matters: reversing it would
 *      lose the rest of the list.
 * If the position is beyond the end of the list (or negative), nothing is
 * inserted and a message is shown.
 * Returns the head of the list. */
Node* add_at_position(Node* head, int data, int position) {
    if (position < 0) {
        cout << "Invalid position " << position << ", nothing inserted." << endl;
        return head;
    }

    if (position == 0) {
        return add_at_beginning(head, data);    // Inserting at the front is a special case
    }

    // Walk to the node just before the wanted position
    Node* current = head;
    for (int i = 0; i < position - 1 && current != nullptr; i++) {
        current = current->link;    // Move forward one node at a time
    }

    if (current == nullptr) {       // We ran off the end: the position is too far
        cout << "Position " << position << " is beyond the end of the list, nothing inserted." << endl;
        return head;
    }

    // Only create the node once we know the position is valid
    Node* ptr = new Node;
    ptr->data = data;
    ptr->link = current->link;      // New node points to the node that comes after
    current->link = ptr;            // The node before now points to the new node
    return head;
}

/* delete_at_position: removes the node at the given position and frees its memory.
 * Steps:
 *   1. If the list is empty, there is nothing to delete.
 *   2. If the position is 0, make the second node the new head and delete the old first node.
 *   3. Otherwise walk to the node just BEFORE the one to delete, save the address
 *      of the node to delete in a temporary pointer, make the earlier node
 *      skip over it, then delete it. (The temporary pointer is needed: if
 *      the link were changed first, the address of the node to delete
 *      would be lost and its memory could never be freed.)
 * If the position does not exist, nothing is deleted and a message is shown.
 * Returns the head of the list (which changes if the first node is deleted). */
Node* delete_at_position(Node* head, int position) {
    if (head == nullptr) {          // The list is empty, nothing to delete
        cout << "The list is empty, nothing to delete." << endl;
        return head;
    }
    if (position < 0) {
        cout << "Invalid position " << position << ", nothing deleted." << endl;
        return head;
    }

    if (position == 0) {            // Deleting the first node
        Node* temp = head;          // Remember the node to delete
        head = head->link;          // The second node becomes the first node
        delete temp;                // Free the memory of the old first node
        return head;
    }

    // Walk to the node just before the one to delete
    Node* current = head;
    for (int i = 0; i < position - 1 && current != nullptr; i++) {
        current = current->link;
    }

    // Both the previous node and the node to delete must exist
    if (current != nullptr && current->link != nullptr) {
        Node* temp = current->link;     // The node to be deleted
        current->link = temp->link;     // Skip over it: link to the node after it
        delete temp;                    // Free the memory of the deleted node
    } else {
        cout << "Position " << position << " does not exist, nothing deleted." << endl;
    }
    return head;
}

/* print_list: displays every value in the list from the first node to the last.
 * It follows the links until it reaches nullptr, the end of the list. */
void print_list(Node* head) {
    Node* ptr = head;               // Start at the first node
    while (ptr != nullptr) {
        cout << ptr->data << " ";
        ptr = ptr->link;            // Move to the next node
    }
    cout << endl;
}

/* free_list: deletes every node in the list so that no memory is leaked.
 * The next node's address is saved BEFORE each delete, because after a node
 * is deleted its link can no longer be read. */
void free_list(Node* head) {
    while (head != nullptr) {
        Node* next = head->link;    // Save the address of the next node
        delete head;                // Free the current node
        head = next;                // Move on to the saved node
    }
}

int main() {
    // Create the first node, with the value 45
    Node* head = new Node;
    head->data = 45;
    head->link = nullptr;

    // Create the second node, with the value 98
    Node* current = new Node;
    current->data = 98;
    current->link = nullptr;

    head->link = current;           // Link the first node to the second node
    // The list is now: 45 -> 98

    head = add_at_beginning(head, 10);  // List: 10 -> 45 -> 98
    print_list(head);                   // Prints: 10 45 98

    head = delete_at_position(head, 1); // Removes the node at position 1 (45). List: 10 -> 98
    print_list(head);                   // Prints: 10 98

    // The next steps show the remaining functions
    head = add_at_end(head, 77);        // List: 10 -> 98 -> 77
    print_list(head);

    head = add_at_position(head, 55, 2);    // Inserts 55 at position 2. List: 10 -> 98 -> 55 -> 77
    print_list(head);

    free_list(head);                    // Release all the memory before the program ends
    return 0;
}