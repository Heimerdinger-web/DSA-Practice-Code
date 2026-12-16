/*
 * ============================================================================
 * ALGORITHM: DEPTH-FIRST SEARCH (DFS) - GRAPH TRAVERSAL
 * ============================================================================
 * 1. Initialize a Stack and mark all nodes in the graph as unvisited.
 * 2. Pick a starting node (index 0):
 *    - Mark it as visited.
 *    - Display/process the node.
 *    - Push it onto the top of the stack.
 * 3. Repeat while the stack is NOT empty:
 *    a. Peek at the node currently on top of the stack.
 *    b. Check for an adjacent (connected) unvisited neighbor:
 *       - IF an unvisited neighbor exists:
 *         * Mark that neighbor as visited.
 *         * Display/process the neighbor.
 *         * Push it onto the top of the stack (dive deeper).
 *       - ELSE (no unvisited neighbors remain / dead end):
 *         * Pop the top node off the stack (backtrack).
 * 4. Once the stack is empty, reset all 'visited' flags to false.
 * ============================================================================
 */


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 5 //maximum number of vertices(nodes) the graph can hold

//Blueprint for a node
struct Node {
    char label;   //Name of the node (e.g A, B, C, etc.)
    bool visited;
};


// ---- STACK VARIABLES ----
// DFS uses a stack to remember the path of the nodes so it can backtrack when it hits a dead end.
int stack[MAX];
int top = -1; //-1 means the stack is empty


// ---- GRAPH VARIABLES ----
struct Node* lstNodes[MAX]; //An array of pointers to all the nodes in the graph, each pointer stores the memory address of noe node in the graph
int adjMatrix[MAX][MAX];    //2D table storing connections between nodes: 1 = connected, 0 = not connected
int nodeCount = 0;          //keeps track of how many nodes are in the graph

//---- STACK FUNCTIONS ----
//push a node index on top of the stack
void push(int item){
    stack[++top] = item;
}

//pop a node index off the top of the stack (used when backtracking)
int pop(){
    return stack[top--];
}

//peek at the top node index on the stack without removing itq
int peek(){
    return stack[top];
}

//Check if stack is empty 
bool isStackEmpty(){
    return top == -1;
}

//---- GRAPH FUNCTIONS ----
//add a node to the graph
void addNode(char label){
    struct Node* newnode = (struct Node*) malloc(sizeof(struct Node)); 
    newnode->label = label; 
    newnode->visited = false; //Every new node starts as unvisited
    lstNodes[nodeCount++] = newnode; //Add the new node to the list of nodes in the graph
}

//Connect two nodes together (undirected edge: goes both ways)
void addEdge(int start, int end){
    adjMatrix[start][end] = 1; //Mark the connection from start to end
    adjMatrix[end][start] = 1; //Mark the connection from end to start (undirected)
}

//print the letter of the node at a given index
void displayNode(int nodeIndex){
    printf("%c ", lstNodes[nodeIndex]->label);
}

// Search the row in adjMatrix for the first connected neighbor that hasn't been visited yet. Return its index or -1 if none found.
int getAdjUnvisitedNode(int nodeIndex){
    for(int i = 0; i < nodeCount; i++){

        //Check if there's a connection (1) and if the neighbor hasn't been visited yet
        if(adjMatrix[nodeIndex][i] == 1 && lstNodes[i]->visited == false){
            return i; //Return the index of the first unvisited neighbor
        }
    }
    return -1; //Return -1 if no unvisited neighbor is found
}

//perform Depth First Search starting fron node 0 ('S')
void depthFirstSearch(){
    int i;

    //1. Start at the first node (index 0) and mark it as visited
    lstNodes[0]->visited = true; //Mark the starting node as visited
    displayNode(0); 
    push(0);                     //Push the starting node onto the stack

    //2. Keep exploring until the stack is empty
    while(!isStackEmpty()){
        //Look at the node on top of the stack and find one unvisited neighbor
        int unvisitedNode = getAdjUnvisitedNode(peek());

        //If no unvisited neighbor exist, we hit a dead end -> backtack by popping the stack
        if(unvisitedNode == -1){
            pop();
        }
        else{
            //found an unvisited neighbor. Visit it, print it, and push it onto the stack
            lstNodes[unvisitedNode]->visited = true;
            displayNode(unvisitedNode);
            push(unvisitedNode); 
        }
    }
}

int main(){
    int i, j;


    //Initialize the 5 X 5 adjacency matrix to all 0s (no connections)
    for(i = 0; i < MAX; i++){
        for(j = 0; j < MAX; j++){
            adjMatrix[i][j] = 0;
        }
    }


    //Creating the 5 nodes (indices 0 to 4)
    addNode('S'); //index 0
    addNode('A'); //index 1 
    addNode('B'); //index 2
    addNode('C'); //index 3
    addNode('D'); //index 4

    //Connecting the nodes with edges
    addEdge(0, 1); //S - A
    addEdge(0, 2); //S - B
    addEdge(1, 3); //A - C
    addEdge(1, 4); //A - D  
    addEdge(2, 4); //B - D
    addEdge(3, 4); //C - D
    addEdge(2, 3); //B - C

    //Running DFS (Output: S A C D B)
    printf("Depth First Search: ");
    depthFirstSearch();

    return 0;
}