/**
 * @file task4.cpp
 * @brief Implements functions to compute the height of the propositional logic parse trees.
 *
 * The height of the tree corresponds to the complexity or the maximum depth of nested operations
 * within the formula. This information can be useful for complexity analysis or optimization.
 *
 * @page task4_page Task 4: Compute Tree Height
 * @ingroup task4_page
 * @details The height is calculated recursively as one plus the maximum height of the left and right subtrees.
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

// --- Task 4 Functions ---

/**
 * @brief Computes the height of the general propositional logic parse tree (char-based).
 * @ingroup task4_page
 * @param root A pointer to the root of the tree.
 * @return The height of the tree (number of nodes on the longest path from the root to a leaf).
 * * @complexity
 * Time: O(T), where T is the number of nodes in the tree.
 * Space: O(H), where H is the height of the tree, for the recursion stack.
 */
int heightChar(node* root) {
    if (root == NULL)
        return 0;

    int leftheight = heightChar(root->left);
    int rightheight = heightChar(root->right);

    // Max height of subtrees + 1 (for the current node)
    return 1 + max(leftheight, rightheight);
}

/**
 * @brief Computes the height of the CNF parse tree (string-based).
 * @ingroup task4_page
 * @param root A pointer to the root of the CNF tree.
 * @return The height of the CNF tree.
 * * @complexity
 * Time: O(T_cnf), where T_cnf is the number of nodes in the CNF tree.
 * Space: O(H_cnf), where H_cnf is the height of the tree, for the recursion stack.
 */
int heightCNF(nodeCNF* root) {
    if (root == NULL)
        return 0;

    int leftheight = heightCNF(root->left);
    int rightheight = heightCNF(root->right);

    return 1 + max(leftheight, rightheight);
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
 * @brief Demonstration of Task 4 functionality.
 * Builds a sample tree and calculates its height.
 * @return 0 on successful execution.
 */
int main()
{
    cout << "--- Task 4: Compute Tree Height ---" << endl;

    // Build sample tree for P > (Q * ~R)
    string prefix_char = "> P * Q ~ R";
    int index_char = 0;
    node *root_char = buildParseTreeCharDemo(prefix_char, index_char);

    cout << "Formula Prefix: " << prefix_char << endl;
    int height = heightChar(root_char);
    cout << "Height of the parse tree: " << height << " nodes deep." << endl;

    // --- Task 8: Cleanup ---
    deleteTree(root_char);
    cout << "\nMemory for the tree successfully deallocated (Task 8)." << endl;

    return 0;
}
