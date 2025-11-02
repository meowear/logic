/**
 * @file task1.cpp
 * @brief Implements functionalities for propositional formula conversion and input handling.
 *
 * @section @details This includes reading DIMACS CNF files, determining operator precedence, and converting
 * infix expressions to prefix (Polish) notation.
 *
 * @page task1_page Task 1: Expression Conversion (Infix, Prefix, CNF File Reading)
 * @ingroup task1_page
 * @section This task focuses on preparing the input formula for tree construction.
 * It handles raw file input (CNF) and standard algebraic notation (Infix) conversion.
 */

#include <bits/stdc++.h>
using namespace std;

// --- Task 2 Structures (Required for Context and future integration) ---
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

// --- Task 8 Functions: Memory Cleanup (Required for completeness) ---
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

// --- Task 1 Functions ---

/**
 * @brief Reads a CNF formula from a file in DIMACS format and stores it as a vector of integer vectors.
 * @ingroup task1_page
 * @param filepath The path to the DIMACS CNF file.
 * @return A vector of vectors, where each inner vector represents a clause (a set of literals).
 * * @complexity
 * Time: O(M), where M is the total number of characters in the file.
 * Space: O(L_total), where L_total is the total number of literals.
 */
vector<vector<int>> readfile(string filepath)
{
    fstream file(filepath, ios::in);
    if (!file.is_open())
    {
        cout << "Error: Cannot open file " << filepath << endl;
        return {};
    }

    vector<vector<int>> v;
    string line;
    while (getline(file, line))
    {
        if (line.empty() || line[0] == 'p' || line[0] == 'c') continue;

        vector<int> row;
        stringstream sinput(line);
        int num;
        while (sinput >> num)
        {
            if (num == 0) break;
            row.push_back(num);
        }
        v.push_back(row);
    }
    file.close();
    return v;
}

/**
 * @brief Returns the precedence level of a propositional logic operator.
 * @ingroup task1_page
 * @param c The character operator.
 * @return An integer representing the precedence (higher number means higher precedence). Returns -1 for non-operators.
 * * @complexity
 * Time: O(1)
 * Space: O(1)
 */
int priority(char c)
{
    switch(c)
    {
        case '>': return 1;
        case '+': return 2;
        case '*': return 3;
        case '~': return 4;
        default: return -1;
    }
}

/**
 * @brief Checks if a character is a supported propositional logic operator.
 * @ingroup task1_page
 * @param c The character to check.
 * @return 1 if it is an operator, 0 otherwise.
 * * @complexity
 * Time: O(1)
 * Space: O(1)
 */
int isOperator(char c)
{
    if(c == '~' || c == '+' || c == '*' || c == '>') return 1;
    return 0;
}

/**
 * @brief Converts an infix propositional logic expression to a prefix expression (Polish notation).
 * @ingroup task1_page
 * @param str The infix expression string.
 * @return The resulting prefix expression string.
 * * @complexity
 * Time: O(N), where N is the length of the input string.
 * Space: O(N), for the stack and the resulting prefix string.
 */
string infixtoprefix(string str)
{
    string ans = "";
    stack<char> s;
    reverse(str.begin(), str.end());

    // Swap parentheses for right-to-left scanning
    for(int i = 0; i < str.size(); i++)
    {
       if(str[i] == '(') str[i] = ')';
       else if(str[i] == ')') str[i] = '(';
    }

    for(char c : str)
    {
        if(isalnum(c)) ans += c;
        else if(c == '(') s.push(c);
        else if(c == ')')
        {
            while(!s.empty() && s.top() != '(')
            {
                ans += s.top();
                s.pop();
            }
            if (!s.empty()) s.pop();
        }
        else if(isOperator(c))
        {
            // Right-associativity for '>' and '~', Left-associativity for '+' and '*'
            if(c == '>' || c == '~')
            {
                while(!s.empty() && priority(c) <= priority(s.top()))
                {
                    ans += s.top();
                    s.pop();
                }
            } else {
                while(!s.empty() && priority(c) < priority(s.top()))
                {
                    ans += s.top();
                    s.pop();
                }
            }
            s.push(c);
        }
    }

    while(!s.empty())
    {
        ans += s.top();
        s.pop();
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

/**
 * @brief Converts a single CNF clause (vector of integer literals) into a prefix string representation.
 * @ingroup task1_page
 * @param clause A vector of integer literals.
 * @return The prefix string representation of the clause (e.g., "(+ ~1 2 3)").
 * * @complexity
 * Time: O(L), where L is the number of literals in the clause.
 * Space: O(L), for the resulting prefix string.
 */
string clauseToPrefix(vector<int>& clause)
{
    string s = "(+"; // Clause is an OR chain
    for (int lit : clause)
    {
        s += " ";
        if (lit < 0) s += "~" + to_string(-lit);
        else s += to_string(lit);
    }
    s += ")";
    return s;
}

/**
 * @brief Converts a complete CNF formula (vector of clauses) into a single prefix string.
 * @ingroup task1_page
 * @param cnf The CNF formula as a vector of integer clauses.
 * @return The prefix string representation of the entire CNF formula.
 * * @complexity
 * Time: O(L_total), where L_total is the total number of literals in the CNF formula.
 * Space: O(L_total), for the final prefix string.
 */
string cnfToPrefix(vector<vector<int>>& cnf)
{
    if (cnf.empty()) return "";

    string prefix = clauseToPrefix(cnf[0]);

    for (size_t i = 1; i < cnf.size(); i++)
    {
        string nextClause = clauseToPrefix(cnf[i]);
        // Combine with previous prefix using AND (*)
        prefix = "(* " + prefix + " " + nextClause + ")";
    }
    return prefix;
}

/**
 * @brief Demonstration of Task 1 functionality.
 * Reads a sample infix expression and converts it to prefix notation.
 * @return 0 on successful execution.
 */
int main()
{
    string str = "P*Q+~R>S";
    cout << "--- Task 1: Expression Conversion ---" << endl;
    cout << "Sample Infix: " << str << endl;

    // Convert Infix to Prefix
    string prefix = infixtoprefix(str);
    cout << "Prefix (Polish Notation): " << prefix << endl;

    // Simulate reading a CNF file and converting it to prefix
    vector<vector<int>> sample_cnf = {{1, -2, 3}, {-1, 2}};
    string cnf_prefix = cnfToPrefix(sample_cnf);
    cout << "Sample CNF to Prefix: " << cnf_prefix << endl;

    // --- Task 8: Cleanup Placeholder ---
    // Although no trees are created in this demo, the cleanup functions are included for completeness.
    node* root = NULL;
    deleteTree(root);

    return 0;
}
