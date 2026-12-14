/*
A network router stores numerical IP address identifiers in an AVL Tree. Due to frequent
additions and removals, the router must prevent the tree from becoming skewed.
Requirements:
    1. Insert the following values:
        40, 20, 60, 10, 30, 50, 70, 25, 35
    2. Implement a function:
        Node* search(Node* root, int key);
    3. Search for 25, 55, and 70.
    4. Delete the root node.
    5. Insert 15, 5, 65, 75, 80.
    6. Delete all leaf nodes whose values are greater than 60.
    7. Rebalance the tree after each deletion.
    8. Display the final tree and its height.
Challenge: Implement a function that returns all leaf nodes in ascending order without modifying
*/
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

void updateHeight(Node *root)
{
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);

    if (leftHeight > rightHeight)
        root->height = leftHeight + 1;
    else
        root->height = rightHeight + 1;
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

Node *rightRotate(Node *root)
{
    Node *newRoot = root->left;
    Node *midSubtree = newRoot->right;

    newRoot->right = root;
    root->left = midSubtree;

    updateHeight(root);
    updateHeight(newRoot);

    cout << "Right rotation at Node: " << root->data << endl;

    return newRoot;
}

Node *leftRotate(Node *root)
{
    Node *newRoot = root->right;
    Node *midSubtree = newRoot->left;

    newRoot->left = root;
    root->right = midSubtree;

    updateHeight(root);
    updateHeight(newRoot);

    cout << "Left rotation at Node: " << root->data << endl;

    return newRoot;
}

Node *insert(Node *root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else
        return root;

    updateHeight(root);

    int bf = getBalance(root);

    // LL
    if (bf > 1 && value < root->left->data)
        return rightRotate(root);

    // RR
    if (bf < -1 && value > root->right->data)
        return leftRotate(root);

    // LR
    if (bf > 1 && value > root->left->data)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL
    if (bf < -1 && value < root->right->data)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node *findMin(Node *root)
{
    Node *current = root;

    while (current->left != NULL)
        current = current->left;

    return current;
}

Node *deleteNode(Node *root, int value)
{
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else
    {
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }
        else if (root->left == NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }
        else
        {
            Node *temp = findMin(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
    }

    updateHeight(root);

    int bf = getBalance(root);

    // LL
    if (bf > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR
    if (bf > 1 && getBalance(root->left) < 0)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR
    if (bf < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL
    if (bf < -1 && getBalance(root->right) > 0)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node *search(Node *root, int key)
{
    if (root == NULL || root->data == key)
        return root;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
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

// collects in ascending order
void collectLeaves(Node *root, int leaves[], int &count)
{
    if (root == NULL)
        return;

    collectLeaves(root->left, leaves, count);

    if (root->left == NULL && root->right == NULL)
    {
        leaves[count] = root->data;
        count++;
    }

    collectLeaves(root->right, leaves, count);
}

// find the smallest current leaf greater than 60
bool findLeafGreaterThan60(Node *root, int &value)
{
    if (root == NULL)
        return false;

    if (findLeafGreaterThan60(root->left, value))
        return true;

    if (root->left == NULL && root->right == NULL && root->data > 60)
    {
        value = root->data;
        return true;
    }

    return findLeafGreaterThan60(root->right, value);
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

    int values[] = {40, 20, 60, 10, 30, 50, 70, 25, 35};

    cout << "========== INITIAL INSERTIONS ==========\n";

    for (int i = 0; i < 9; i++)
    {
        root = insert(root, values[i]);
        cout << "Inserted: " << values[i] << endl;
    }

    cout << "\n========== SEARCHING ==========\n";

    int searchValues[] = {25, 55, 70};

    for (int i = 0; i < 3; i++)
    {
        Node *result = search(root, searchValues[i]);

        if (result != NULL)
            cout << searchValues[i] << " found!\n";
        else
            cout << searchValues[i] << " not found!\n";
    }

    cout << "\n========== DELETE ROOT NODE ==========\n";

    if (root != NULL)
    {
        int rootValue = root->data;

        cout << "Deleting root: " << rootValue << endl;

        root = deleteNode(root, rootValue);

        cout << "New Root: " << root->data << endl;
        cout << "Tree Height: " << getHeight(root) << endl;
        displayBalanceFactors(root);
    }

    int newValues[] = {15, 5, 65, 75, 80};

    cout << "\n========== ADDITIONAL INSERTIONS ==========\n";

    for (int i = 0; i < 5; i++)
    {
        cout << "\nInserting: " << newValues[i] << endl;

        root = insert(root, newValues[i]);

        cout << "Root: " << root->data << endl;
        cout << "Tree Height: " << getHeight(root) << endl;

        displayBalanceFactors(root);
    }

    cout << "\n========== DELETE LEAF NODES GREATER THAN 60 ==========\n";

    int leafValue;

    while (findLeafGreaterThan60(root, leafValue))
    {
        cout << "\nDeleting Leaf: " << leafValue << endl;

        root = deleteNode(root, leafValue);

        cout << "Root: " << root->data << endl;
        cout << "Tree Height: " << getHeight(root) << endl;

        displayBalanceFactors(root);
    }

    cout << "\n========== FINAL AVL TREE ==========\n";

    cout << "Inorder Traversal: ";
    displayInorder(root);

    cout << "\nFinal Height: " << getHeight(root) << endl;

    cout << "\nFinal Balance Factors:\n";
    displayBalanceFactors(root);

    int leaves[100];
    int count = 0;

    collectLeaves(root, leaves, count);

    cout << "\nLeaf Nodes in Ascending Order: ";

    for (int i = 0; i < count; i++)
        cout << leaves[i] << " ";

    cout << endl;

    destroy(root);

    return 0;
}
