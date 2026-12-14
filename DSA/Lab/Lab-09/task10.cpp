
#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    int height;
    Node *left;
    Node *right;
};

int rotationCount = 0;

int getHeight(Node *root)
{
    if (root == NULL)
        return 0;

    return root->height;
}

int getBalance(Node *root)
{
    if (root == NULL)
        return 0;

    return getHeight(root->left) - getHeight(root->right);
}

Node *createNode(int value)
{
    Node *newNode = new Node;

    newNode->data = value;
    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Normal BST insertion
Node *insertBST(Node *root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insertBST(root->left, value);
    else if (value > root->data)
        root->right = insertBST(root->right, value);

    return root;
}

// Calculate height recursively
int calculateHeight(Node *root)
{
    if (root == NULL)
        return 0;

    int leftHeight = calculateHeight(root->left);
    int rightHeight = calculateHeight(root->right);

    if (leftHeight > rightHeight)
        root->height = leftHeight + 1;
    else
        root->height = rightHeight + 1;

    return root->height;
}

void displayInorder(Node *root)
{
    if (root == NULL)
        return;

    displayInorder(root->left);
    cout << root->data << " ";
    displayInorder(root->right);
}

void displayBalanceFactors(Node *root)
{
    if (root == NULL)
        return;

    displayBalanceFactors(root->left);

    cout << "Node: " << root->data
         << " | Height: " << root->height
         << " | BF: " << getBalance(root) << endl;

    displayBalanceFactors(root->right);
}

int countNodes(Node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Convert BST into a right-skewed chain
void treeToVine(Node *&root)
{
    Node dummy;

    dummy.left = NULL;
    dummy.right = root;

    Node *tail = &dummy;
    Node *rest = tail->right;

    while (rest != NULL)
    {
        if (rest->left != NULL)
        {
            // Right rotation
            Node *temp = rest->left;

            rest->left = temp->right;
            temp->right = rest;

            rest = temp;
            tail->right = rest;

            rotationCount++;

            cout << "Right rotation performed!\n";
        }
        else
        {
            tail = rest;
            rest = rest->right;
        }
    }

    root = dummy.right;
}

// Compress the right-skewed chain using left rotations
void compress(Node *&root, int count)
{
    Node dummy;

    dummy.left = NULL;
    dummy.right = root;

    Node *scanner = &dummy;

    for (int i = 0; i < count; i++)
    {
        Node *child = scanner->right;

        if (child == NULL || child->right == NULL)
            break;

        Node *grandChild = child->right;

        // Left rotation
        scanner->right = grandChild;
        child->right = grandChild->left;
        grandChild->left = child;

        scanner = grandChild;

        rotationCount++;

        cout << "Left rotation performed!\n";
    }

    root = dummy.right;
}

// Convert existing BST into a balanced tree
void convertToAVL(Node *&root)
{
    int n = countNodes(root);

    // Step 1: Create a right-skewed chain
    cout << "\n========== STEP 1: TREE TO VINE ==========\n";

    treeToVine(root);

    // Step 2: Calculate the largest perfect tree size
    int m = 1;

    while (m <= n)
        m = 2 * m + 1;

    m = (m - 1) / 2;

    // Step 3: Compress extra nodes
    cout << "\n========== STEP 2: COMPRESS ==========\n";

    compress(root, n - m);

    // Step 4: Continue compressing to balance the tree
    while (m > 1)
    {
        m = m / 2;
        compress(root, m);
    }

    // Update heights after all rotations
    calculateHeight(root);
}

bool verifyAVL(Node *root)
{
    if (root == NULL)
        return true;

    int bf = getBalance(root);

    if (bf < -1 || bf > 1)
        return false;

    return verifyAVL(root->left) && verifyAVL(root->right);
}

void destroy(Node *root)
{
    if (root == NULL)
        return;

    destroy(root->left);
    destroy(root->right);

    delete root;
}

int main()
{
    Node *root = NULL;

    int values[] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};

    cout << "========== CONSTRUCTING NORMAL BST ==========\n";

    for (int i = 0; i < 10; i++)
    {
        root = insertBST(root, values[i]);
        cout << values[i] << " inserted!\n";
    }

    calculateHeight(root);

    cout << "\n========== ORIGINAL BST ==========\n";

    cout << "Inorder Traversal: ";
    displayInorder(root);

    cout << "\nOriginal Tree Height: "
         << getHeight(root) << endl;

    cout << "\nOriginal Balance Factors:\n";
    displayBalanceFactors(root);

    cout << "\nTotal Nodes: " << countNodes(root) << endl;

    // Convert the existing BST into AVL
    convertToAVL(root);

    cout << "\n========== FINAL AVL TREE ==========\n";

    cout << "Inorder Traversal: ";
    displayInorder(root);

    cout << "\nFinal Tree Height: "
         << getHeight(root) << endl;

    cout << "\nFinal Balance Factors:\n";
    displayBalanceFactors(root);

    cout << "\nTotal Nodes: " << countNodes(root) << endl;

    cout << "Total Rotations: " << rotationCount << endl;

    cout << "\n========== AVL VERIFICATION ==========\n";

    if (verifyAVL(root))
        cout << "All balance factors are between -1 and +1.\n";
    else
        cout << "Tree is not AVL balanced!\n";

    destroy(root);

    return 0;
}
