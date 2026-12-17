
#include <iostream>
#include <vector>

struct Element {
    int row;
    int col;
    int value;
};

int main() {
    int rows = 4, cols = 5;
    int denseMatrix[4][5] = {
        {0, 0, 3, 0, 4},
        {0, 0, 5, 7, 0},
        {0, 0, 0, 0, 0},
        {0, 2, 6, 0, 0}
    };

     //Create a vector to store the non-zero elements of the sparse matrix
    std::vector<Element> sparseMatrix;

    // 1. Place the metadata header at Index 0 (count starts at 0)
    sparseMatrix.emplace_back(Element{rows, cols, 0});

    // 2. Scan the dense matrix and push non-zero elements from Index 1 onward
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (denseMatrix[i][j] != 0) {
                sparseMatrix.emplace_back(Element{i, j, denseMatrix[i][j]});
            }
        }
    }

    // 3. Update Index 0's value with the total non-zero count (size minus the header)
    sparseMatrix[0].value = sparseMatrix.size() - 1;

    // 4. Display the full triplet table including Index 0
    std::cout << "Index\tRow\tCol\tValue\n";
    std::cout << "-----------------------------\n";
    for (size_t i = 0; i < sparseMatrix.size(); i++) {
        std::cout << i << "\t"
                  << sparseMatrix[i].row << "\t"
                  << sparseMatrix[i].col << "\t"
                  << sparseMatrix[i].value << "\n";
    }

    return 0;
}
