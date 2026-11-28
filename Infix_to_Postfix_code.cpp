/*
 * Program: Infix to Postfix conversion and Postfix evaluation using a stack (C++)
 *
 * What this program does:
 *   1. Reads an infix expression from the user, e.g.  (12+3)*4
 *   2. Converts it to postfix (also called Reverse Polish Notation), e.g.  12 3 + 4 *
 *   3. Evaluates the postfix expression and prints the answer, e.g.  60
 *
 * Why postfix?
 *   In infix, the order of evaluation depends on operator precedence and
 *   brackets, which are awkward for a computer to handle. In postfix, the
 *   operator comes AFTER its operands, so no brackets or precedence rules are
 *   needed and the expression can be evaluated in one left-to-right scan
 *   using a stack.
 *
 * Input rules:
 *   - Operands are whole numbers (one or more digits) or letters/variable names.
 *   - Supported operators: +  -  *  /  ^  (^ means "raised to the power of")
 *   - Brackets ( ) are allowed. Spaces are ignored.
 *   - Letters can be converted to postfix (e.g. A+B*C) but cannot be evaluated,
 *     because they have no numeric value.
 */

/* ALGORITHM FOR INFIX TO POSTFIX CONVERSION

1. Scan the infix expression from left to right
2. If the symbol is an operand, append it to the postfix expression
3. If the symbol is a left parenthesis, push it onto the stack
4. If the symbol is a right parenthesis, pop operators from the stack and append them to the postfix expression until a left parenthesis is encountered (which is then discarded)
5. If the symbol is an operator:
   - While the stack is not empty and the precedence of the operator at the top of the stack is greater than or equal to the current operator, pop operators from the stack and append them to the postfix expression
   - Push the current operator onto the stack
6. After scanning all symbols, pop any remaining operators from the stack and append them to the postfix expression

NOTE: In step 5, the power operator ^ is a special case. It is "right
associative", so 2^3^2 means 2^(3^2) = 512, not (2^3)^2 = 64. For ^ the code
therefore pops only operators with STRICTLY greater precedence.

NESO ACADEMY YOUTUBE LINK: https://youtu.be/qmz9nFacAOE
*/

/* ALGORITHM FOR POSTFIX EXPRESSION EVALUATION

1. Scan the postfix expression from left to right
2. If the symbol is an operand, push it onto the stack
3. If the symbol is an operator, pop two operands from the stack, perform the operation, and push the result back onto the stack
4. At the end, the result will be the only element left on the stack

NESO ACADEMY YOUTUBE LINK: https://youtu.be/imfuqa9E6O8
*/

#include <iostream>
#include <cstring>      // strlen
#include <cctype>       // isdigit, isalpha, isalnum
using namespace std;

#define MAX 100                   // Whenever MAX is used in the code, it is replaced by 100
#define POSTFIX_MAX (2 * MAX + 1) // The postfix string needs extra room for the spaces
                                  // that separate its symbols, plus the '\0' at the end

/* ---------- Global variables ----------
 * These are declared globally so that every function can use them. */

int stack[MAX];             // The stack. During conversion it holds operators and
                            // brackets; during evaluation it holds numbers.
char infix[MAX];            // Stores the infix expression typed by the user (max 99 characters)
char postfix[POSTFIX_MAX];  // Stores the converted postfix expression
int top = -1;               // Index of the top element of the stack.
                            // -1 means the stack is empty (array indexes start at 0).

/* ---------- Stack operations ---------- */

/* isEmpty: returns true if the stack has no elements. */
bool isEmpty() {
    return top == -1;
}

/* isFull: returns true if the stack has reached its maximum size.
 * The last valid index is MAX - 1. */
bool isFull() {
    return top == MAX - 1;
}

/* push: places a value on top of the stack.
 * If the stack is full, a message is shown and nothing is stored. */
void push(int value) {
    if (isFull()) {
        cout << "Stack Overflow" << endl;
    } else {
        top++;                  // Move top up to the next free slot
        stack[top] = value;     // Store the value there
    }
}

/* pop: removes the top value from the stack and returns it.
 * If the stack is empty, a message is shown and -1 is returned. */
int pop() {
    if (isEmpty()) {
        cout << "Stack Underflow" << endl;
        return -1;
    }
    int value = stack[top];     // Read the top value
    top--;                      // Move top down (the old slot is now free)
    return value;
}

/* peek: returns the top value WITHOUT removing it. Returns -1 if empty.
 * Used when converting, to look at the operator on top before deciding
 * whether to pop it. */
int peek() {
    if (isEmpty())
        return -1;
    return stack[top];
}

/* ---------- Helper functions ---------- */

/* space: returns true if the character is a blank (space or tab).
 * Blanks in the infix expression are skipped. */
bool space(char c) {
    return c == ' ' || c == '\t';
}

/* isOperator: returns true if the character is one of the supported operators. */
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

/* precedence: returns how strongly an operator binds. A higher number is
 * evaluated first:  ^ (3)  is above  * and / (2)  which are above  + and - (1).
 * Anything else, including '(', returns 0. Because '(' has the lowest value,
 * an operator is never popped past a left bracket during conversion. */
int precedence(char symbol) {
    switch (symbol) {
        case '^':
            return 3;
        case '*':
        case '/':
            return 2;
        case '+':
        case '-':
            return 1;
        default:
            return 0;
    }
}

/* power: calculates base raised to the power of exponent using whole numbers.
 * Used instead of pow() from <cmath>, because pow() works with decimal
 * (double) numbers and can give slightly wrong results when converted back to int.
 * Example: power(2, 3) = 2 x 2 x 2 = 8. */
int power(int base, int exponent) {
    int result = 1;
    for (int i = 0; i < exponent; i++)
        result = result * base;
    return result;
}

/* ---------- Infix to postfix conversion ---------- */

/* inToPost: converts the expression stored in infix[] into postfix[].
 * Every symbol written to postfix[] is followed by a space. This keeps
 * numbers apart, so "12" and "3" are not mistaken for "123".
 * Returns true on success, or false if the expression has a problem
 * (unbalanced brackets or an invalid character). */
bool inToPost() {
    int i;                          // i scans the infix expression
    int j = 0;                      // j is the next free position in the postfix expression
    int len = strlen(infix);        // Length of the infix expression

    top = -1;                       // Make sure the stack starts empty

    // Scan the entire expression from left to right
    for (i = 0; i < len; i++) {
        char symbol = infix[i];     // The current symbol

        // Skip blanks
        if (space(symbol))
            continue;

        /* HANDLING THE OPERANDS
         * A letter or digit starts an operand. An operand can be several
         * characters long (e.g. 125 or total), so copy all of them. */
        if (isalnum(symbol)) {
            while (i < len && isalnum(infix[i]))
                postfix[j++] = infix[i++];
            i--;                    // Step back one place, because the for loop adds 1 again
            postfix[j++] = ' ';     // Separate this operand from the next symbol
        }

        /* HANDLING THE PARENTHESES */
        else if (symbol == '(') {
            push(symbol);           // A left bracket always goes on the stack
        }
        else if (symbol == ')') {
            // Pop operators into the postfix expression until the matching '(' is found
            while (!isEmpty() && peek() != '(') {
                postfix[j++] = pop();
                postfix[j++] = ' ';
            }
            if (isEmpty()) {        // Ran out of stack without finding '('
                cout << "Error: unbalanced brackets, a ')' has no matching '('." << endl;
                return false;
            }
            pop();                  // Discard the '(' by popping it and NOT storing it
        }

        /* HANDLING THE OPERATORS */
        else if (isOperator(symbol)) {
            // Pop operators already on the stack that must be done BEFORE this one.
            // The stack operator goes first if its precedence is higher, or if
            // it is equal (left to right order). ^ is the exception: equal
            // precedence is NOT popped, because ^ is evaluated right to left.
            while (!isEmpty() &&
                   (precedence(peek()) > precedence(symbol) ||
                   (precedence(peek()) == precedence(symbol) && symbol != '^'))) {
                postfix[j++] = pop();
                postfix[j++] = ' ';
            }
            push(symbol);           // Then put the current operator on the stack
        }

        /* ANYTHING ELSE IS NOT ALLOWED */
        else {
            cout << "Error: invalid character '" << symbol << "'." << endl;
            return false;
        }
    }

    /* Step 6 of the algorithm: after scanning everything, pop the operators
     * still waiting on the stack and append them to the postfix expression. */
    while (!isEmpty()) {
        char op = pop();
        if (op == '(') {            // A '(' left over was never closed
            cout << "Error: unbalanced brackets, a '(' has no matching ')'." << endl;
            return false;
        }
        postfix[j++] = op;
        postfix[j++] = ' ';
    }

    if (j > 0)
        j--;                        // Remove the extra space left at the very end
    postfix[j] = '\0';              // The null character marks the end of the string
    return true;
}

/* ---------- Postfix evaluation ---------- */

/* post_eval: evaluates the expression stored in postfix[].
 * The answer is stored in "result". Returns true on success, or false if
 * the expression cannot be evaluated (letters, division by zero, etc.). */
bool post_eval(int &result) {
    int len = strlen(postfix);
    top = -1;                       // Reuse the stack, so start it empty

    for (int i = 0; i < len; i++) {
        char symbol = postfix[i];

        // Skip the spaces that separate the symbols
        if (space(symbol))
            continue;

        if (isdigit(symbol)) {
            /* HANDLING A NUMBER (operand)
             *
             * WHY THE CODE READS DIGITS ONE BY ONE INSTEAD OF CHECKING A RANGE
             * LIKE 0 TO 9999999999999999:
             *   The postfix expression is stored as TEXT (an array of
             *   characters), not as numbers. Each element of the array is a
             *   single character, so the number 125 is really three separate
             *   characters '1', '2', '5'. The condition symbol >= '0' &&
             *   symbol <= '9' only checks whether ONE character is a digit.
             *   It cannot be compared against a big number such as 9999999999999999,
             *   because the program never sees "125" as a single value until we
             *   build it ourselves. On top of that, an int can only hold up to
             *   about 2,147,483,647, so a number of 16 digits would not fit anyway.
             *
             * HOW A MULTI-DIGIT NUMBER IS BUILT:
             *   Read the digits left to right and, for each one, multiply the
             *   number so far by 10 and add the new digit. For "125":
             *       start 0  ->  0 x 10 + 1 = 1  ->  1 x 10 + 2 = 12  ->  12 x 10 + 5 = 125
             *   The spaces written by inToPost() tell us where one number ends
             *   and the next begins (otherwise "12 3" and "123" would look the same).
             *
             * Subtracting '0' converts a digit character to its numeric value,
             * because the digit characters are stored in order: '5' - '0' = 5. */
            int number = 0;
            while (i < len && isdigit(postfix[i])) {
                number = number * 10 + (postfix[i] - '0');
                i++;
            }
            i--;                    // Step back one place, because the for loop adds 1 again
            push(number);           // The finished number goes onto the stack
        }
        else if (isalpha(symbol)) {
            cout << "Cannot evaluate: the expression contains letters, which have no numeric value." << endl;
            return false;
        }
        else {
            /* HANDLING AN OPERATOR
             * An operator needs two operands, so at least two values must
             * be on the stack (top is the index, so top >= 1 means 2 or more). */
            if (top < 1) {
                cout << "Error: invalid expression, an operator is missing its operands." << endl;
                return false;
            }

            // Pop the top two values. The one popped first is the RIGHT operand (b),
            // the second is the LEFT operand (a). Order matters for - / and ^.
            int b = pop();
            int a = pop();

            switch (symbol) {
                case '+':
                    push(a + b);    // Do the operation and push the answer back
                    break;
                case '-':
                    push(a - b);
                    break;
                case '*':
                    push(a * b);
                    break;
                case '/':
                    if (b == 0) {
                        cout << "Error: division by zero." << endl;
                        return false;
                    }
                    push(a / b);    // Whole-number division: 7 / 2 gives 3
                    break;
                case '^':
                    if (b < 0) {
                        cout << "Error: negative powers are not supported." << endl;
                        return false;
                    }
                    push(power(a, b));  // a raised to the power of b
                    break;
            }
        }
    }

    // A valid expression leaves exactly one value on the stack: the answer
    if (top != 0) {
        cout << "Error: invalid expression." << endl;
        return false;
    }
    result = pop();                 // The remaining element is the final result
    return true;
}

/* ---------- Output ---------- */

/* print: displays the postfix expression. */
void print() {
    int i = 0;
    cout << "The equivalent postfix expression is: ";
    while (postfix[i] != '\0') {    // Print until the null character is reached
        cout << postfix[i];
        i++;
    }
    cout << endl;
}

int main() {
    int result;

    cout << "Enter the infix expression: ";
    // getline reads a whole line (including spaces) and never writes past MAX characters.
    // The old gets() function is unsafe and has been removed from modern C and C++.
    cin.getline(infix, MAX);

    // Convert infix to postfix. Stop if the expression was invalid.
    if (!inToPost())
        return 1;

    print();                        // Show the postfix expression

    // Evaluate the postfix expression and show the answer
    if (post_eval(result))
        cout << "The result is: " << result << endl;

    return 0;
}