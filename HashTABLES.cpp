#include <iostream>
#include <string>
#define SIZE 10 //Number of slots in the hash table

/*THe custorm hash function */
//The extra SIZE are to ensure that there are no negative values
int HashFunction(int key){
    return ((key % SIZE) + SIZE) % SIZE;
}

/*The Probe function - Searches for an empty slot for a key */
//It is called when there is a collision
//H[] is the hash table, the array that holds all the stored keys
//probe needs it because it has to look inside the table to see which slots are occupied and which are free
//Arrays passed as parameters are treated as pointers, eg int H[] is actually int *H
int Probe(int H[], int key){
    // index is where the key would go if there were no collisons (home slot)
    int index = HashFunction(key);  //Start at the Key's original positon
    int i = 0;                      //How many steps we have moved forward from the home slot

    while(H[(index + i) % SIZE] != 0){ //While that specific index does not have a  zero (is not empty)...
        i++; //...Move one slot forward
    if(i == SIZE) return -1; //Checked every slot, the table is full.
    }
    return (index + i) % SIZE; //Return the first empty slot
}

/* THe Insert function stores a key in the hash table*/
void insert(int H[], int key){
    int index = HashFunction(key);
    if(H[index] != 0)
        index = Probe(H, key);

    if(index == -1){
        std::cout << "Could not insert " << key << "Hash table is full!" << std::endl;
            return;
    }
    H[index] = key;                            
}

/*Search looks for the Key stored in the Hash table */

int Search(int H[], int key){
    int index = HashFunction(key);
    int i = 0; //Keeps tracks of how many steps we have moved

    while(H[(index + i) % SIZE] != key){
        if(H[(index + 1) % SIZE] == 0){return -1;} //Empty slot, key is not there
        i++;
        if(i == SIZE)
            return -1; //Checked every slot, key is not there
        
    }
    return (index + i) % SIZE; //Return index where key is found
}


int main(){
    int HT[SIZE] = {0}; //Hash table with every slot set to 0

    insert(HT, 12); //12 -> index 2
    insert(HT, 25); //25 -> index 5
    insert(HT, 35); //35 hashes to 5(taken), moves to index 6
    insert(HT, 26); //26 hashes to 6(taken), moves to index 7
    insert(HT, 45); //45 hashes to 5(taken), moves to index 8
    insert(HT, 55); //55 hashes to 5(taken), moves to index 9
    insert(HT, 65); //65 hashes to 5(taken), wraps around to index 0
    insert(HT, 75); //75 hashes to 5(taken), moves to index 1
    insert(HT, 85); //65 hashes to 5(taken), 2(also taken), moves to 3
    insert(HT, 95); //95 hashes to 5(taken), moves to index 4
    //All 10 slots are filled.

    //Search for 26, it hashes to index 6, but index 6 holds 35..
    //..so search moves on to index 7 where 26 is found
    int result = Search(HT, 26);
    if (result == -1){std::cout << "Key not found!" << std::endl;}
    else
        std::cout << "Key found at index: " << result << std::endl;

    return 0;
    
}