#include <stdio.h>
#include <stdlib.h>

// 1. BLUEPRINT FOR A NODE
struct node {
   int data;                     // The actual value stored in the room
   struct node *leftChild;       // Pointer (edge) to the smaller left node
   struct node *rightChild;      // Pointer (edge) to the larger right node
};

// Global pointer marking the very top entrance of our tree
struct node *root = NULL;

// 2. FUNCTION TO ADD A NEW NUMBER INTO THE TREE
void insert(int data) {
   // Carve out space in memory for a brand new node
   struct node *tempNode = (struct node*) malloc(sizeof(struct node));
   struct node *current;         // Scout pointer to walk down the tree
   struct node *parent;          // Trailing pointer to remember the previous node

   // Set up the new node with its number and no children yet
   tempNode->data = data;
   tempNode->leftChild = NULL;
   tempNode->rightChild = NULL;

   // If the tree is completely empty, this new node becomes the root
   if(root == NULL) {
      root = tempNode;
   } else {
      current = root;            // Start our scout at the top of the tree
      parent = NULL;

      while(1) {                 // Loop until we find an empty spot
         parent = current;       // Before moving down, save our current spot as 'parent'

         // If the new number is SMALLER, go left
         if(data < parent->data) {
            current = current->leftChild; // Move scout down the left edge

            // If that left spot is empty (NULL), attach the new node there!
            if(current == NULL) {
               parent->leftChild = tempNode;
               return;           // Done inserting, exit the function
            }
         } 
         // If the new number is LARGER (or equal), go right
         else {
            current = current->rightChild; // Move scout down the right edge

            // If that right spot is empty (NULL), attach the new node there!
            if(current == NULL) {
               parent->rightChild = tempNode;
               return;           // Done inserting, exit the function
            }
         }
      }
   }
}

//3. FUNCTION TO SEARCH FOR A NUMBER IN THE TREE
int search(int data) {
   struct node *current = root;  // Start our scout at the top of the tree

   // Loop down the tree until we find the number or hit a dead end
   while(current != NULL) {
      if(current->data == data) { // Found it!
         return 1;                 // Return true (1)
      } else if(data < current->data) {
         current = current->leftChild;  // Go left
      } else {
         current = current->rightChild; // Go right
      }
   }
   return 0;                     // If we reach here, the number is not in the tree
}

// 4. FUNCTION TO READ THE TREE (IN-ORDER)
void inorder_traversal(struct node* root) {
   // Base case: Only keep going if we haven't hit a dead end (NULL)
   if(root != NULL) {
      inorder_traversal(root->leftChild);  // Step 1: Go Left (pauses this function on the stack)
      printf("%d ", root->data);           // Step 2: Print current node
      inorder_traversal(root->rightChild); // Step 3: Go Right (pauses this function on the stack)
   }
}

// 5. FUNCTION TO READ THE TREE (PRE-ORDER)
void preorder_traversal(struct node* root) {
   // Base case: Only keep going if we haven't hit a dead end (NULL)
   if(root != NULL) {
      printf("%d ", root->data);           // Step 1: Print current node
      preorder_traversal(root->leftChild);  // Step 2: Go Left (pauses this function on the stack)
      preorder_traversal(root->rightChild); // Step 3: Go Right (pauses this function on the stack)
   }
}

// 6. FUNCTION TO READ THE TREE (POST-ORDER)
void postorder_traversal(struct node* root) {
   // Base case: Only keep going if we haven't hit a dead end (NULL)
   if(root != NULL) {
      postorder_traversal(root->leftChild);  // Step 1: Go Left (pauses this function on the stack)
      postorder_traversal(root->rightChild); // Step 2: Go Right (pauses this function on the stack)
      printf("%d ", root->data);            // Step 3: Print current node
   }
}

// 7. MAIN PROGRAM
int main() {
   int i;
   struct node* root = NULL;  // Initialize the root of the tree
   int array[7] = { 27, 14, 35, 10, 19, 31, 42 };

   // Insert each number one by one to build the tree
   for(i = 0; i < 7; i++)
      insert(array[i]);

   printf("Inorder traversal: ");
   inorder_traversal(root);      // Start walking the tree from the top
   printf("\n");

   printf("Preorder traversal: ");
   preorder_traversal(root);     // Start walking the tree from the top
   printf("\n");

   printf("Postorder traversal: ");
   postorder_traversal(root);    // Start walking the tree from the top
   printf("\n");

   return 0;
}
