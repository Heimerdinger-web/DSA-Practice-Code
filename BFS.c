/*
 * ============================================================================
 * ALGORITHM: BREADTH-FIRST SEARCH (BFS) - GRAPH TRAVERSAL
 * ============================================================================
 * 1. Initialize a Queue and mark all nodes in the graph as unvisited.
 * 2. Pick a starting node (index 0):
 *    - Mark it as visited.
 *    - Display/process the node.
 *    - Enqueue (add) it to the back of the queue.
 * 3. Repeat while the queue is NOT empty:
 *    a. Dequeue (remove) the node at the front of the queue.
 *    b. Find all adjacent (connected) unvisited neighbors of that node:
 *       - Mark each unvisited neighbor as visited.
 *       - Display/process each neighbor.
 *       - Enqueue each neighbor to the back of the queue.
 * 4. Once the queue is empty, reset all 'visited' flags to false.
 * ============================================================================
 */



#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 5;

//Blueprint for a node
struct Node {
    char label;
    bool visited;
};


// ---- QUEUE VARIABLES ----
int queue[MAX];
int front = 0; //Starting index of the front queue
int rear = -1; //Starting index of the rear queue
int queueItemCount = 0; //Keeps track of how many items are in the queue


// ---- GRAPH VARIABLES ----
struct Node* lstNodes[MAX]; //An array of pointers to all the nodes in the graph, each pointer stores the memory address of one node in the graph
int adjMatrix[MAX][MAX];    //2D table storing connections(edges) between nodes: 1 = connected, 0 = not connected
int nodeCount = 0;          //keeps track of how many nodes are in the graph

//---- QUEUE FUNCTIONS ----
//Add a node index to the rear(back) of the queue
void enqueue(int item){
    queue[++rear] = item; //Increment rear and add the item to the queue
    queueItemCount++;          //Increment the count of items in the queue
}

//Remove and return and index from the front of the queue
int dequeue(){
    queueItemCount--;          //Decrement the count of items in the queue
    return queue[front++];     //Return the item at the front and increment front
}

//Check if the queue is empty
bool isQueueEmpty(){
    return queueItemCount == 0; //Return true if the queue is empty, false otherwise
}

//---- GRAPH FUNCTIONS ----
//Add a node to the graph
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

//Display the label of a node given its index
void displayNode(int nodeIndex){
    printf("%c ", lstNodes[nodeIndex]->label);
}   

//Get the next adjacent unvisited node
int getAdjUnvisitedNode(int nodeIndex){
    for(int i = 0; i < nodeCount; i++){

        //Check if there's a connection (1) and if the neighbor hasn't been visited yet
        if(adjMatrix[nodeIndex][i] == 1 && lstNodes[i]->visited == false){
            return i; //Return the index of the first unvisited neighbor
        }
    }
    return -1; //Return -1 if no unvisited neighbor is found
}

//BFS algorithm implementation (starting from node 0 ('S))
void breadthFirstSearch(){
    int i;

    //1. Start at the first node (index 0) and mark it as visited
    lstNodes[0]->visited = true; //Mark the starting node as visited
    displayNode(0); 
    enqueue(0);                     //Enqueue the starting node

    int unvisitedNode;

    while(!isQueueEmpty()){
        //2. Dequeue a node from the queue and display it
        int currentNode = dequeue(); //Dequeue the front node
        unvisitedNode = getAdjUnvisitedNode(currentNode); //Get the first unvisited neighbor of the dequeued node(current Node)

        while(unvisitedNode != -1){ //While there are still unvisited neighbors
            lstNodes[unvisitedNode]->visited = true; //Mark the neighbor as visited
            displayNode(unvisitedNode);              //Display the neighbor
            enqueue(unvisitedNode);                  //Enqueue the neighbor
            unvisitedNode = getAdjUnvisitedNode(currentNode); //Get the next unvisited neighbor
        }
    }

    //3. Reset the visited flags for all nodes in the graph so that BFS can be run again if needed
    for(i = 0; i < nodeCount; i++){
        lstNodes[i]->visited = false; //Reset visited flag
    }
}

int main(){
    int i, j;

    //Initialize the adjacency matrix to 0 (no connections)
    for(i = 0; i < nodeCount; i++){
        for(j = 0; j < nodeCount; j++){
            adjMatrix[i][j] = 0;
        }
    }

    //Creating the 5 nodes (indices 0 to 4)
    addNode('S'); //index 0 
    addNode('A'); //index 1
    addNode('B'); //index 2
    addNode('C'); //index 3
    addNode('D'); //index 4


    //Connecting the nodes (creating edges)
    addEdge(0, 1); //S - A
    addEdge(0, 2); //S - B
    addEdge(0, 3); //S - C
    addEdge(1, 4); //A - D
    addEdge(2, 4); //B - D
    addEdge(3, 4); //C - D

    printf("Breath Fist Search: ");
    breadthFirstSearch(); 

    return 0;
}




