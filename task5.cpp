/**
 * @file task5.cpp
 * @brief Implements functions to generate a complete truth table for a propositional formula.
 *
 * This task involves collecting all unique atoms, generating all 2^N truth assignments,
 * and recursively evaluating the truth value of the formula for each assignment.
 *
 * @page task5_page Task 5: Truth Table Generation & Evaluation
 * @ingroup task5_page
 * @details This is the core semantic analysis module, determining if a formula is a tautology,
 * contradiction, or contingency.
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

// --- Task 5 Functions ---

/**
 * @brief Recursively collects all unique propositional atoms from the parse tree.
 * @ingroup task5_page
 * @param current A pointer to the current node.
 * @param atomset A reference to a set of characters to store the unique atoms found.
 * * @complexity
 * Time: O(T * log V), where T is the number of nodes and V is the number of unique atoms.
 * Space: O(H + V), for the recursion stack and atom set.
 */
void getatoms(node *current,set<char> &atomset)
{
    if(current==NULL)
        return;

    // If the node data is an atom (not an operator)
    if(current->data != '*' && current->data != '+' && current->data != '>' && current->data != '~')
    {
        atomset.insert(current->data);
    }

    getatoms(current->left,atomset);
    getatoms(current->right,atomset);
}

/**
 * @brief Evaluates the truth value of the propositional logic formula for a single truth assignment.
 * @ingroup task5_page
 * @param current A pointer to the current node (subformula).
 * @param truthvalues A map containing the truth assignment for each atom.
 * @return The boolean truth value of the subformula rooted at the current node.
 * * @complexity
 * Time: O(T), where T is the number of nodes in the (sub)tree.
 * Space: O(H), where H is the height of the tree, for the recursion stack.
 */
bool evaluate_string(node* current, map<char,bool> &truthvalues) {
    if (current == nullptr)
        return false;

    // Base case: Leaf node (atom)
    if (current->left == nullptr && current->right == nullptr)
        return truthvalues[current->data];

    // Case: Unary operator (Negation)
    if (current->data == '~')
        return !evaluate_string(current->right, truthvalues);

    // Recursively evaluate subformulas
    bool left = evaluate_string(current->left, truthvalues);
    bool right = evaluate_string(current->right, truthvalues);

    // Case: Binary operators
    switch (current->data)
    {
        case '*': return left && right; // AND
        case '+': return left || right; // OR
        case '>': return (!left) || right; // IMPLICATION (A -> B is ~A OR B)
        default: return false;
    }
}

/**
 * @brief Generates all possible truth assignments and evaluates the formula for each,
 * outputting a complete truth table (char-based tree).
 * @ingroup task5_page
 * @param root A pointer to the root of the general propositional logic parse tree.
 * * @complexity
 * Time: O(T * 2^V), where V is the number of unique atoms and T is the number of nodes in the tree.
 * Space: O(T + V), for the tree storage, map, set, and recursion stack.
 */
void gettruthvalue_char(node *root)
{
    set<char> atomset;
    getatoms(root,atomset);

    if(atomset.size() > 20)
    {
        cout << "The truth table is too large to generate (too many atoms)." << endl;
        return;
    }
    map<char,bool> truthvalues;

    vector<char> atoms(atomset.begin(), atomset.end());
    int n = atoms.size();
    cout << "\nTruth Table:\n";
    for(char a: atoms) cout << a << " ";
    cout << "| Result\n";
    cout << string(2*n + 9, '-') << "\n";

    // Iterate through all 2^n truth assignments
    for(int i = 0; i < (1 << n); i++)
    {
        // Set up the current assignment using bit manipulation
        for(int j = 0; j < n; j++)
        {
            // Read bit (0 or 1)
            bool val = i & (1 << (n-j-1));
            truthvalues[atoms[j]] = val;
            cout << val << " ";
        }
        // Evaluate the formula
        bool val = evaluate_string(root, truthvalues);
        cout << "| " << val << "\n";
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
 * @brief Demonstration of Task 5 functionality.
 * Builds a sample tree for a well-known formula and prints its truth table.
 * @return 0 on successful execution.
 */
int main()
{
    cout << "--- Task 5: Truth Table Generation & Evaluation ---" << endl;

    // Build sample tree for P > (Q + ~P) (a tautology)
    string prefix_char = "> P + Q ~ P";
    int index_char = 0;
    node *root_char = buildParseTreeCharDemo(prefix_char, index_char);

    cout << "Formula Prefix: " << prefix_char << endl;
    gettruthvalue_char(root_char);

    // --- Task 8: Cleanup ---
    deleteTree(root_char);
    cout << "\nMemory for the tree successfully deallocated (Task 8)." << endl;

    return 0;
}
