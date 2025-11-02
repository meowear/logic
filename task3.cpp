/**
 * @file task3.cpp
 * @brief Implements the in-order traversal of the parse trees to reconstruct the fully parenthesized infix expression.
 *
 * This task serves as a validation step for the tree structure built in Task 2, ensuring
 * that the formula logic is correctly preserved through the prefix-to-tree conversion.
 *
 * @page task3_page Task 3: Infix Reconstruction (Inorder Traversal)
 * @ingroup task3_page
 * @details The in-order traversal, coupled with appropriate parentheses insertion based on operator type,
 * yields the standard fully parenthesized infix expression.
 * @subpage task8_page
 */

#include <bits/stdc++.h>
using namespace std;

// --- Task 2 Structures ---
/**
 * @brief Structure representing a node in the general propositional logic parse tree (char-based).
 * @ingroup task2_page
 */
struct node
{
    char data;
    node* left;
    node* right;

    node(char val)
    {
        data = val;
        left = NULL;
        right = NULL;
    }
};

/**
 * @brief Structure representing a node in the CNF-specific parse tree (string-based).
 * @ingroup task2_page
 */
struct nodeCNF
{
    string data;
    nodeCNF* left;
    nodeCNF* right;

    nodeCNF(string val)
    {
        data = val;
        left = NULL;
        right = NULL;
    }
};

// --- Task 8 Functions: Memory Cleanup ---

/**
 * @brief Recursively deallocates all nodes in a general propositional logic parse tree.
 * @ingroup task8_page
 * @param root A pointer to the root of the tree to delete.
 */
void deleteTree(node* root)
{
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

/**
 * @brief Recursively deallocates all nodes in a CNF parse tree.
 * @ingroup task8_page
 * @param root A pointer to the root of the CNF tree to delete.
 */
void deleteCNFTree(nodeCNF* root)
{
    if (root == NULL) return;
    deleteCNFTree(root->left);
    deleteCNFTree(root->right);
    delete root;
}

// --- Task 3 Functions ---

/**
 * @brief Performs an in-order traversal of the general propositional logic parse tree (char-based)
 * to reconstruct and print the fully parenthesized infix expression.
 * @ingroup task3_page
 * @param current A pointer to the current node.
 * * @complexity
 * Time: O(T), where T is the number of nodes in the parse tree.
 * Space: O(H), where H is the height of the tree, for the recursion stack.
 */
void printInfixChar(node *current)
{
    if(current==NULL)
        return;

    // Binary operators require parentheses and left/right children
    if(current->data == '*' || current->data == '+' || current->data == '>')
    {
        cout << "(";
        printInfixChar(current->left);
        cout << current->data;
        printInfixChar(current->right);
        cout << ")";
    }

    // Unary operator (Negation) requires the operator before the right child
    else if(current->data == '~')
    {
        cout << "~";
        printInfixChar(current->right);
    }

    // Atom (leaf node)
    else
    {
        cout<< current->data;
    }
}

/**
 * @brief Performs an in-order traversal of the CNF parse tree (string-based)
 * to reconstruct and print the fully parenthesized infix expression.
 * @ingroup task3_page
 * @param current A pointer to the current node.
 * * @complexity
 * Time: O(T_cnf * K), where T_cnf is the number of nodes in the CNF tree and K is the max length of a literal string.
 * Space: O(H_cnf), where H_cnf is the height of the CNF tree, for the recursion stack.
 */
void printInfixCNF(nodeCNF* current)
{
    if (current == nullptr) return;

    // Binary operators
    if (current->data == "*" || current->data == "+")
    {
        cout << "(";
        printInfixCNF(current->left);
        cout << current->data;
        printInfixCNF(current->right);
        cout << ")";
    }

    // Unary operator (Negation)
    else if (current->data == "~")
    {
        cout << "~";
        printInfixCNF(current->right);
    }

    // Atom/Literal (leaf node)
    else
    {
        cout << current->data;
    }
}

// Helper function to build a tree for demonstration
node * buildParseTreeCharDemo(string prefix, int &index) {
    if (index >= prefix.size()) return NULL;
    char c = prefix[index]; index++;
    node* current = new node(c);
    if (c == '~') { current->right = buildParseTreeCharDemo(prefix, index); }
    else if (c == '*' || c == '+' || c == '>') {
        current->left = buildParseTreeCharDemo(prefix, index);
        current->right = buildParseTreeCharDemo(prefix, index);
    }
    return current;
}

/**
 * @brief Demonstration of Task 3 functionality.
 * Builds a sample tree and prints its inorder traversal (infix expression).
 * @return 0 on successful execution.
 */
int main()
{
    cout << "--- Task 3: Infix Reconstruction ---" << endl;

    // Build sample tree for (P->Q) * ~R
    string prefix_char = "* > P Q ~ R";
    int index_char = 0;
    node *root_char = buildParseTreeCharDemo(prefix_char, index_char);

    cout << "Prefix: " << prefix_char << endl;
    cout << "Infix Reconstruction: ";
    printInfixChar(root_char);
    cout << endl;

    // --- Task 8: Cleanup ---
    deleteTree(root_char);
    cout << "\nMemory for the general tree successfully deallocated (Task 8)." << endl;

    // Note: CNF tree demonstration requires complex building logic, focusing on the main char-based tree here.

    return 0;
}
