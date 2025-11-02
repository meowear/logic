/**
 * @file task2.cpp
 * @brief Implements the construction of rooted binary parse trees from prefix notation.
 *
 * This task is essential for transforming the linear formula string into a structured
 * representation that can be efficiently analyzed and manipulated by subsequent tasks.
 * Two functions are provided: one for general character-based formulas, and one for
 * CNF formulas with integer literals.
 *
 * @page task2_page Task 2: Parse Tree Construction
 * @ingroup task2_page
 * @details This module contains the core recursive logic for building the AST (Abstract Syntax Tree)
 * from the prefix (Polish) notation generated in Task 1.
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

    /**
     * @brief Constructor for the node structure.
     * @param val The character value to store in the node.
     */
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

    /**
     * @brief Constructor for the nodeCNF structure.
     * @param val The string value to store in the node.
     */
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

// --- Task 2 Functions ---

/**
 * @brief Constructs a rooted binary parse tree from a prefix expression (char-based).
 * @ingroup task2_page
 * @param prefix The prefix expression string.
 * @param index A reference to the current index in the prefix string.
 * @return A pointer to the root of the constructed parse tree (or subtree).
 * * @complexity
 * Time: O(N), where N is the length of the prefix expression.
 * Space: O(N), for storing the tree nodes.
 */
node * buildParseTreeChar(string prefix, int &index)
{
    if (index >= prefix.size())
        return NULL;

    char c = prefix[index];
    index++;

    node* current = new node(c);

    // Unary operator: only a right child
    if (c == '~')
    {
        current->right = buildParseTreeChar(prefix, index);
    }
    // Binary operators: both left and right children
    else if (c == '*' || c == '+' || c == '>')
    {
        current->left = buildParseTreeChar(prefix, index);
        current->right = buildParseTreeChar(prefix, index);
    }
    // Atoms: leaf nodes, no recursion

    return current;
}

/**
 * @brief Constructs a rooted binary parse tree for a CNF formula given as a vector of clauses (string-based literals).
 * @ingroup task2_page
 * @param v The CNF formula as a vector of integer clauses.
 * @param index The index of the clause currently being processed (works backwards from the last clause).
 * @return A pointer to the root of the constructed CNF parse tree.
 * * @complexity
 * Time: O(L_total), where L_total is the total number of literals across all clauses.
 * Space: O(L_total), for storing the tree nodes.
 */
nodeCNF* buildCNFParseTree(vector<vector<int>>& v, int index)
{
    if (v.empty() || index < 0)
          return NULL;

    vector<int> &clause = v[index];
    nodeCNF* clauseNode = NULL;

    if (!clause.empty())
    {
        // Construct the OR chain for the current clause
        nodeCNF* current = NULL;
        for (int lit : clause)
        {
            nodeCNF* litNode = new nodeCNF(to_string(abs(lit)));
            if (lit < 0)
            {                    
                nodeCNF* neg = new nodeCNF("~");
                neg->right = litNode;
                litNode = neg;
            }

            if (current == NULL)
            {
                current = litNode;
            } else {
                nodeCNF* or_node = new nodeCNF("+");
                or_node->left = current;
                or_node->right = litNode;
                current = or_node;
            }
        }
        clauseNode = current;
    }

    if (index - 1 >= 0)
    {   // Combine with previous clauses using AND (*)
        nodeCNF* restTree = buildCNFParseTree(v, index - 1);
        nodeCNF* andNode = new nodeCNF("*");
        andNode->left = restTree;
        andNode->right = clauseNode;
        return andNode;
    } else {
        return clauseNode;
    }
}

/**
 * @brief Demonstration of Task 2 functionality.
 * Builds both a general and a CNF parse tree from prefix strings.
 * @return 0 on successful execution.
 */
int main()
{
    cout << "--- Task 2: Parse Tree Construction ---" << endl;

    // 1. General Formula Tree (Char-based)
    string prefix_char = "*+PQ~R"; // Represents (P+Q)*~R
    int index_char = 0;
    node *root_char = buildParseTreeChar(prefix_char, index_char);
    cout << "General Tree built for prefix: " << prefix_char << endl;

    // 2. CNF Formula Tree (String-based)
    // Sample CNF: (1 OR ~2) AND (3)
    vector<vector<int>> sample_cnf = {{1, -2}, {3}};
    nodeCNF* root_cnf = buildCNFParseTree(sample_cnf, sample_cnf.size() - 1);
    cout << "CNF Tree built for clauses: (1 V ~2) ^ (3)" << endl;

    // --- Task 8: Cleanup ---
    deleteTree(root_char);
    deleteCNFTree(root_cnf);
    cout << "\nMemory for both trees successfully deallocated (Task 8)." << endl;

    return 0;
}
