#include <stdio.h>
#include <stdlib.h>

// Define the structure for a single node in the AVL tree
struct Node {
   int data;
   struct Node *leftChild;
   struct Node *rightChild;
   int height; // Stores how tall the tree is from this node down
};

// Function prototype so other functions know max() exists
int max(int a, int b);

// Safely get the height of a node (returns 0 if the node doesn't exist)
int height(struct Node *N){//We pass a pointer as a parameter to the function, which allows us to access the node's heigh property.
   if (N == NULL)
      return 0;
   return N->height;
}

// Helper function to return the larger of two numbers (used to calculate node height)
int max(int a, int b){
   return (a > b) ? a : b;
}

// Create a brand new node in memory with default values
struct Node *newNode(int data){
   struct Node *node = (struct Node *) malloc(sizeof(struct Node));
   node->data = data;
   node->leftChild = NULL;
   node->rightChild = NULL;
   node->height = 1; // A new node starts at the bottom as a leaf (height 1)
   return (node);
}

// RIGHT ROTATION: Fixes a Left-Left (LL) imbalance by pulling 'x' up to the top
struct Node *rightRotate(struct Node *y){
   struct Node *x = y->leftChild;   // 'x' is the left child that will become the new root
   struct Node *T2 = x->rightChild; // Save 'x's right subtree so we don't lose it

   // Perform the rotation (spin clockwise)
   x->rightChild = y; // 'y' drops down to become 'x's right child
   y->leftChild = T2; // Reattach the saved subtree to 'y's empty left spot

   // Recalculate heights (update 'y' first because it is now below 'x')
   y->height = max(height(y->leftChild), height(y->rightChild)) + 1;
   x->height = max(height(x->leftChild), height(x->rightChild)) + 1;

   return x; // Return the new top node
}

// LEFT ROTATION: Fixes a Right-Right (RR) imbalance by pulling 'y' up to the top
struct Node *leftRotate(struct Node *x){
   struct Node *y = x->rightChild;  // 'y' is the right child that will become the new root
   struct Node *T2 = y->leftChild;  // Save 'y's left subtree so we don't lose it

   // Perform the rotation (spin counter-clockwise)
   y->leftChild = x;  // 'x' drops down to become 'y's left child
   x->rightChild = T2; // Reattach the saved subtree to 'x's empty right spot

   // Recalculate heights (update 'x' first because it is now below 'y')
   x->height = max(height(x->leftChild), height(x->rightChild)) + 1;
   y->height = max(height(y->leftChild), height(y->rightChild)) + 1;

   return y; // Return the new top node
}

// Calculate Balance Factor: (Left Height - Right Height)
// Acceptable values are -1, 0, or 1. Anything outside this range triggers a rotation.
int GetBalanceFactor(struct Node *N){
   if (N == NULL)
      return 0;
   return height(N->leftChild) - height(N->rightChild);
}

// Recursively insert a new number and rebalance the tree on the way back up
struct Node *insertNode(struct Node *node, int data){
   // 1. Standard Binary Search Tree (BST) insertion
   if (node == NULL)
      return (newNode(data)); // Found an empty spot; create and attach the node

   if (data < node->data)
      node->leftChild = insertNode(node->leftChild, data);   // Go left if smaller
   else if (data > node->data)
      node->rightChild = insertNode(node->rightChild, data); // Go right if larger
   else
      return node; // Duplicate values are ignored (handles if data == node->data)

   // 2. Update the height of this ancestor node after adding the new child
   node->height = 1 + max(height(node->leftChild), height(node->rightChild));

   // 3. Check if this node became unbalanced
   int balance = GetBalanceFactor(node);

   // 4. Fix the 4 possible imbalance cases:
   //The "data < node->leftChild"
   if (balance > 1 && data < node->leftChild->data)        // Left-Left (LL): Checks whether the node is heavy on the left (balance > 1), and whether the new data is smaller than the left child's data (data < node->leftchild->data). Knowing a node is heavy on the left (balance > 1) onl tells you the problem is on the left side - it doesn't tell you whether the tree is a straight line (LL) or a bent zigzag (LR). To determine which rotation to perform, you need to compare the new data with the left child's data. If the new data is smaller than the left child's data, it means the new node was inserted into the left subtree of the left child, creating a straight line (LL) imbalance. In this case, a single right rotation is sufficient to fix the imbalance.
      return rightRotate(node);
   if (balance < -1 && data > node->rightChild->data)      // Right-Right (RR): Checks whether the node is heavy on the right (balance < -1), and whether the new data is larger than the right child's data (data > node->rightchild->data).
      return leftRotate(node);
   if (balance > 1 && data > node->leftChild->data) {      // Left-Right (LR): Checks whether the node is heavy on the left (balance > 1), and whether the new data is larger than the left child's data (data > node->leftchild->data).
      node->leftChild = leftRotate(node->leftChild);       //perform a left rotation on the left child of the node...
      return rightRotate(node);//then perform a right rotation on the node itself and return its new root
   }
   if (balance < -1 && data < node->rightChild->data) {    // Right-Left (RL): Checks whether the node is heavy on the right (balance < -1), and whether the new data is smaller than the right child's data (data < node->rightchild->data).
      node->rightChild = rightRotate(node->rightChild);    //perform a right rotation on the right child of the node...
      return leftRotate(node);//then perform a left rotation on the node itself and return its new root
   }

   return node; // Return the node pointer if no rotation was needed
}

// Find the node with the smallest number (used during deletion to find the in-order successor)
// This function is called when deleting a node with two children. It finds the smallest value in the right subtree, which is the next largest number after the node being deleted. This value will replace the deleted node's value to maintain the binary search tree property.
struct Node *minValueNode(struct Node *node){
   struct Node *current = node;
   // Keep going left until there are no smaller numbers
   while (current->leftChild != NULL)
      current = current->leftChild;
   return current;
}

// Recursively delete a node and rebalance the tree on the way back up
struct Node *deleteNode(struct Node *root, int data){
   // 1. Standard BST search to find the node to delete
   if (root == NULL)
      return root; // Number wasn't found in the tree

   if (data < root->data)
      root->leftChild = deleteNode(root->leftChild, data);   // Search left subtree
   else if (data > root->data)
      root->rightChild = deleteNode(root->rightChild, data); // Search right subtree
   else {
      // FOUND THE NODE TO DELETE! Handle the 3 deletion cases:

      // Case A & B: Node has 0 children (leaf) OR only 1 child
      if ((root->leftChild == NULL) || (root->rightChild == NULL)) {
         // Grab whichever child exists (or NULL if it's a leaf)
         // Does root have a left child? if YES, set temp to the left child, if NO, set temp to the right child
         // temp pointer temporarily holds the memory address of the node to be freed.
         struct Node *temp = root->leftChild ? root->leftChild : root->rightChild;//Checks if the left child exists; if it does, temp points to it. If not, temp points to the right child (which may also be NULL if it's a leaf).

         if (temp == NULL) {
            // No children (leaf node): mark current node for deletion and set pointer to NULL
            temp = root;
            root = NULL;
         } else {
            // One child: overwrite this node's(the root node's content) contents with its single child's contents
            *root = *temp;//The asteriks dereferences both pointers, effectively copying the contents of the child node(temp) into the current node (root). This means the root node now contains the data of its child, and the child node can be deleted without losing the tree structure.
         }
         free(temp); // Free the unused memory
      } 
      // Case C: Node has 2 children
      else {
         // Find the smallest value in the right subtree (the next biggest number)
         struct Node *temp = minValueNode(root->rightChild);

         // Copy that value into this node (replacing the deleted number)
         root->data = temp->data;

         // Recursively delete that duplicate successor node from the right subtree
         root->rightChild = deleteNode(root->rightChild, temp->data);
      }
   }

   // If the tree only had 1 node and we just deleted it, stop here
   if (root == NULL)
      return root;

   // 2. Update the height of the current node after deletion
   root->height = 1 + max(height(root->leftChild), height(root->rightChild));

   // 3. Check if deleting the node made this ancestor unbalanced
   int balance = GetBalanceFactor(root);

   // 4. Rebalance using child balance factors (since there's no newly inserted 'data' to compare)
   
   // Left-Left (LL) Case: Root is heavy on the left and its left child is either balanced or also leans to the left.
   if (balance > 1 && GetBalanceFactor(root->leftChild) >= 0)
      return rightRotate(root);

   // Left-Right (LR) Case: Root is heavy on the left, but its left child leans to the right. This creates a zigzag pattern that requires two rotations to fix.
   if (balance > 1 && GetBalanceFactor(root->leftChild) < 0) {
      root->leftChild = leftRotate(root->leftChild);
      return rightRotate(root);
   }

   // Right-Right (RR) Case: Root is heavy on the right and its right child is either balanced or also leans to the right.
   if (balance < -1 && GetBalanceFactor(root->rightChild) <= 0)
      return leftRotate(root);

   // Right-Left (RL) Case: Root is heavy on the right, but its right child leans to the left. This creates a zigzag pattern that requires two rotations to fix.
   if (balance < -1 && GetBalanceFactor(root->rightChild) > 0) {
      root->rightChild = rightRotate(root->rightChild);
      return leftRotate(root);
   }

   return root; // Return the (possibly new) root of this subtree
}

// Print the tree using "In-Order Traversal" (Left -> Root -> Right)
void printTree(struct Node *root){
   if (root != NULL) {
      printTree(root->leftChild);  // Visit left subtree first
      printf("%d ", root->data);   // Print current node's number
      printTree(root->rightChild); // Visit right subtree last
   }
}

int main(){
   struct Node *root = NULL; // Start with an empty tree

   // Build the AVL tree
   root = insertNode(root, 22);
   root = insertNode(root, 14);
   root = insertNode(root, 72);
   root = insertNode(root, 44);
   root = insertNode(root, 25);
   root = insertNode(root, 63);
   root = insertNode(root, 98);

   printf("AVL Tree: ");
   printTree(root); // Prints: 14 22 25 44 63 72 98

   // Delete node 25 and automatically keep the tree balanced
   root = deleteNode(root, 25);
   printf("\nAfter deletion: ");
   printTree(root); // Prints: 14 22 44 63 72 98

   return 0;
}
