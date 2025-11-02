/**
 * @file task6.cpp
 * @brief Implements the complex, multi-step conversion of a general propositional formula to Conjunctive Normal Form (CNF).
 *
 * The conversion sequence is:
 * 1. Implication Elimination (impl_free): A > B becomes ~A + B.
 * 2. Negation Normal Form (NNF): Pushing negations inward (using De Morgan's laws and double negation).
 * 3. Distribution (distr and cnf): Applying the distributive law of OR over AND.
 *
 * @page task6_page Task 6: Convert to CNF (Implication Elimination, NNF, Distribution)
 * @ingroup task6_page
 * @details This is the formal logic transformation module, converting any formula into an equivalent CNF form.
 * @subpage task8_page
 */

#include <bits/stdc++.h>
using namespace std;

// Forward declaration for mutual recursion
struct node;
node* cnf(node* root);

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

// --- Task 6 Helper Functions ---

/**
 * @brief Creates a deep copy of the given parse tree.
 * @ingroup task6_page
 * @param root A pointer to the root of the tree to copy.
 * @return A pointer to the root of the newly created copy.
 * * @complexity
 * Time: O(T), where T is the number of nodes in the tree.
 * Space: O(T), for the newly created tree nodes.
 */
node* copyTree(node* root)
{
    if (root == NULL) return NULL;
    node* n = new node(root->data);
    n->left = copyTree(root->left);
    n->right = copyTree(root->right);
    return n;
}

/**
 * @brief Eliminates all implication operators ('>') from the parse tree.
 * @ingroup task6_page
 * @details Converts A > B to ~A + B.
 * @param root A pointer to the root of the (sub)tree.
 * @return A pointer to the root of the modified (sub)tree.
 * * @complexity
 * Time: O(T), where T is the number of nodes in the tree.
 * Space: O(H), where H is the height of the tree, for the recursion stack.
 */
node* impl_free(node* root)
{
    if (root == NULL)
        return NULL;

    // Recurse first (post-order traversal)
    root->left = impl_free(root->left);
    root->right = impl_free(root->right);

    if (root->data == '>')
    {
        node* a = root->left;
        node* b = root->right;
        delete root;

        node* notA = new node('~');
        notA->right = a;
        node* orNode = new node('+');
        orNode->left = notA;
        orNode->right = b;
        return orNode; // The new '+' node is the replacement root
    }
    return root;
}

/**
 * @brief Pushes negation operators ('~') inwards towards the atoms, transforming the formula into Negation Normal Form (NNF).
 * @ingroup task6_page
 * @param root A pointer to the root of the (sub)tree.
 * @return A pointer to the root of the modified (sub)tree in NNF.
 * * @complexity
 * Time: O(T), where T is the number of nodes in the tree.
 * Space: O(H), where H is the height of the tree, for the recursion stack.
 */
node* nnf(node* root) {
    if (root == NULL)
        return NULL;

    if (root->data == '~')
    {
        node* c = root->right;

        if (c->data == '~') // Rule: ~~A -> A (Double Negation)
        {
            node* grandChild = c->right;
            delete root;
            delete c;
            return nnf(grandChild);
        }
        // Rule: De Morgan's Law for OR: ~(A + B) -> (~A * ~B)
        else if (c->data == '+')
        {
            node* andNode = new node('*');
            node* a = c->left;
            node* b = c->right;
            delete root;
            delete c;

            node* na = new node('~'); na->right = a;
            node* nb = new node('~'); nb->right = b;
            andNode->left = nnf(na);
            andNode->right = nnf(nb);
            return andNode;
        }
        // Rule: De Morgan's Law for AND: ~(A * B) -> (~A + ~B)
        else if (c->data == '*')
        {
            node* orNode = new node('+');
            node* a = c->left;
            node* b = c->right;
            delete root;
            delete c;

            node* na = new node('~'); na->right = a;
            node* nb = new node('~'); nb->right = b;
            orNode->left = nnf(na);
            orNode->right = nnf(nb);
            return orNode;
        }
        // Negation on an atom or literal, which is in NNF
        else
        {
            return root;
        }
    }

    // Recurse for non-negation nodes
    root->left = nnf(root->left);
    root->right = nnf(root->right);
    return root;
}

/**
 * @brief Implements the distributive law of OR over AND (A + (B*C) -> (A+B)*(A+C)).
 * @ingroup task6_page
 * @details This function is the core of the final CNF conversion step.
 * @param A A pointer to the left child of the OR node.
 * @param B A pointer to the right child of the OR node.
 * @return A pointer to the root of the new distributed subtree (now an AND node).
 * * @complexity
 * Time: O(2^N) in the worst case, due to potential exponential growth.
 * Space: O(2^N) in the worst case, for the size of the resulting CNF tree.
 */
node* distr(node* A, node* B) {
    // Rule: (A1 * A2) + B -> (A1 + B) * (A2 + B)
    if (A->data == '*')
    {
        node* a1 = A->left;
        node* a2 = A->right;
        delete A;

        node* new_left_or = new node('+');
        new_left_or->left = a1;
        new_left_or->right = copyTree(B); // B is used twice, so copy for the first use

        node* new_right_or = new node('+');
        new_right_or->left = a2;
        new_right_or->right = B;

        node* andNode = new node('*');
        andNode->left = cnf(new_left_or);
        andNode->right = cnf(new_right_or);
        return andNode;
    }
    // Rule: A + (B1 * B2) -> (A + B1) * (A + B2)
    if (B->data == '*')
    {
        node* b1 = B->left;
        node* b2 = B->right;
        delete B;

        node* new_left_or = new node('+');
        new_left_or->left = copyTree(A);
        new_left_or->right = b1;

        node* new_right_or = new node('+');
        new_right_or->left = A;
        new_right_or->right = b2;

        node* andNode = new node('*');
        andNode->left = cnf(new_left_or);
        andNode->right = cnf(new_right_or);
        return andNode;
    }

    // A + B (no distribution needed)
    node* orNode = new node('+');
    orNode->left = A;
    orNode->right = B;
    return orNode;
}

/**
 * @brief Recursively converts the NNF formula to Conjunctive Normal Form (CNF) by applying distribution.
 * @ingroup task6_page
 * @param root A pointer to the root of the (sub)tree (which is in NNF).
 * @return A pointer to the root of the modified (sub)tree in CNF.
 * * @complexity
 * Time: O(2^N) in the worst case.
 * Space: O(2^N) in the worst case.
 */
node* cnf(node* root)
{
    if (root == NULL)
        return NULL;

    // Recurse first
    root->left = cnf(root->left);
    root->right = cnf(root->right);

    if (root->data == '+')
    {
        node* new_tree = distr(root->left, root->right);
        delete root;
        return new_tree;
    }
    return root;
}

/**
 * @brief Orchestrates the conversion of a propositional formula parse tree into CNF.
 * @ingroup task6_page
 * @param root A pointer to the root of the initial propositional formula parse tree.
 * @return A pointer to the root of the final CNF tree.
 * * @complexity
 * Time: O(2^N) in the worst case.
 * Space: O(2^N) in the worst case.
 */
node* convertToCNF(node* root)
{
    // 1. Copy the tree to work on a mutable version
    node* cnf_tree = copyTree(root);

    // 2. Eliminate implications (A -> B is ~A + B)
    cnf_tree = impl_free(cnf_tree);
    // 3. Move negations inward (NNF)
    cnf_tree = nnf(cnf_tree);
    // 4. Distribute OR over AND (CNF)
    cnf_tree = cnf(cnf_tree);

    return cnf_tree;
}

// Helper function to print infix for verification
void printInfixChar(node *current) {
    if(current==NULL) return;
    if(current->data == '*' || current->data == '+' || current->data == '>') {
        cout << "(";
        printInfixChar(current->left);
        cout << current->data;
        printInfixChar(current->right);
        cout << ")";
    } else if(current->data == '~') {
        cout << "~";
        printInfixChar(current->right);
    } else {
        cout<< current->data;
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
 * @brief Demonstration of Task 6 functionality.
 * Converts a sample formula to CNF.
 * @return 0 on successful execution.
 */
int main()
{
    cout << "--- Task 6: CNF Conversion ---" << endl;

    // Formula: P > (Q * R) -> CNF: (~P + Q) * (~P + R)
    string prefix_char = "> P * Q R";
    int index_char = 0;
    node *root_original = buildParseTreeCharDemo(prefix_char, index_char);

    cout << "Original Infix: ";
    printInfixChar(root_original);
    cout << endl;

    node* root_cnf = convertToCNF(root_original);

    cout << "CNF Form Infix: ";
    printInfixChar(root_cnf);
    cout << endl;

    // --- Task 8: Cleanup ---
    deleteTree(root_original); // Delete original formula tree
    deleteTree(root_cnf);      // Delete converted CNF tree
    cout << "\nMemory for both trees successfully deallocated (Task 8)." << endl;

    return 0;
}
