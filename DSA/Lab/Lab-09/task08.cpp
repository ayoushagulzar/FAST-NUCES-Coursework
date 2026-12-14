/*
An online shopping platform maintains product IDs in an AVL Tree. Product IDs must
remain sorted, and the inventory system should support dynamic insertion and deletion.
Requirements:
Insert these product IDs:
50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45
Now perform the following operations:
    1. Insert 5, 15, 22, 27.
    2. Delete 80.
    3. Insert 90, 100.
    4. Delete 70 and 60.
    5. After every operation, display:
        o Root node.
        o Height of the tree.
        o Balance factor of every node.
        o Number of rotations performed.
Challenge: Extend your AVL implementation to maintain a global counter for rotations. Count a
double rotation as two individual rotations.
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

int rotationCount = 0;
int operationRotationCount = 0;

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

    rotationCount++;
    operationRotationCount++;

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

    rotationCount++;
    operationRotationCount++;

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
    {
        cout << "LL Rotation\n";
        return rightRotate(root);
    }

    // RR
    if (bf < -1 && value > root->right->data)
    {
        cout << "RR Rotation\n";
        return leftRotate(root);
    }

    // LR
    if (bf > 1 && value > root->left->data)
    {
        cout << "LR Rotation\n";
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL
    if (bf < -1 && value < root->right->data)
    {
        cout << "RL Rotation\n";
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
    {
        cout << "LL Rotation\n";
        return rightRotate(root);
    }

    // LR
    if (bf > 1 && getBalance(root->left) < 0)
    {
        cout << "LR Rotation\n";
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR
    if (bf < -1 && getBalance(root->right) <= 0)
    {
        cout << "RR Rotation\n";
        return leftRotate(root);
    }

    // RL
    if (bf < -1 && getBalance(root->right) > 0)
    {
        cout << "RL Rotation\n";
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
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

void displayTree(Node *root)
{
    cout << "\nRoot: ";

    if (root == NULL)
        cout << "NULL\n";
    else
        cout << root->data << endl;

    cout << "Tree Height: " << getHeight(root) << endl;

    cout << "\nBalance Factors:\n";
    displayBalanceFactors(root);

    cout << "\nRotations in this operation: "
         << operationRotationCount << endl;

    cout << "Total Rotations: "
         << rotationCount << endl;
}

void performInsert(Node *&root, int value)
{
    operationRotationCount = 0;

    cout << "\nInserting: " << value << endl;

    root = insert(root, value);

    displayTree(root);
}

void performDelete(Node *&root, int value)
{
    operationRotationCount = 0;

    cout << "\nDeleting: " << value << endl;

    root = deleteNode(root, value);

    displayTree(root);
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

    int initialValues[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};

    cout << "========== INITIAL INSERTIONS ==========\n";

    for (int i = 0; i < 11; i++)
        performInsert(root, initialValues[i]);

    int insertValues[] = {5, 15, 22, 27};

    cout << "\n========== ADDITIONAL INSERTIONS ==========\n";

    for (int i = 0; i < 4; i++)
        performInsert(root, insertValues[i]);

    cout << "\n========== DELETION ==========\n";

    performDelete(root, 80);

    cout << "\n========== MORE INSERTIONS ==========\n";

    performInsert(root, 90);
    performInsert(root, 100);

    cout << "\n========== FINAL DELETIONS ==========\n";

    performDelete(root, 70);
    performDelete(root, 60);

    cout << "\n========== FINAL ROTATION COUNT ==========\n";
    cout << "Total Rotations: " << rotationCount << endl;

    destroy(root);

    return 0;
}
