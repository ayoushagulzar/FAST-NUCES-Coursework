/*
A university has developed an Emergency Dispatch Management System in which every
emergency request is assigned a unique numerical Priority ID. To ensure that the highest-priority
requests can be accessed efficiently, the system maintains these IDs in an AVL Tree. Each node
stores a unique Priority ID, and the tree must remain height-balanced after every insertion and
deletion. Initially, the dispatch system is empty. The administrator receives the following Priority
IDs in the given order:

45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 50, 60, 80, 5, 8, 7, 27, 26

The administrator then receives a request to insert the Priority ID 6, but there is a catch: this
insertion must be performed only after completing all previous insertions and ensuring that the
AVL property is maintained. After inserting 6, the system receives instructions to delete the
following Priority IDs in sequence:

80, 75, 65, 55, 45, 35

After completing all insertions and deletions, also write code for the following traversals of the
final AVL Tree:
 Inorder Traversal
 Postorder Traversal
 Preorder Traversal
 Levelorder Traversal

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

Node *createNode(int value)
{
    Node *temp = new Node;
    temp->data = value;
    temp->height = 1;
    temp->left = NULL;
    temp->right = NULL;

    return temp;
}

int getHeight(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    else
    {
        return root->height;
    }
}

int getBalance(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }

    return getHeight(root->left) - getHeight(root->right);
}

void updateHeight(Node *root)
{
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);

    if (leftHeight > rightHeight)
    {
        root->height = leftHeight + 1;
    }
    else
    {
        root->height = rightHeight + 1;
    }
}

void printTree(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    cout << "Node: " << root->data
         << " | Height: " << root->height
         << " | BF: " << getBalance(root);

    if (root->left != NULL)
    {
        cout << " | Left: " << root->left->data;
    }

    if (root->right != NULL)
    {
        cout << " | Right: " << root->right->data;
    }

    cout << endl;

    printTree(root->left);
    printTree(root->right);
}

// right rotation (fixes LL case)
Node *rightRotate(Node *root)
{
    Node *newRoot = root->left;
    Node *midSubtree = newRoot->right;

    cout << "\nBefore Right Rotation:" << endl;
    cout << "Root BF: " << getBalance(root)
         << ", Left Child BF: " << getBalance(newRoot) << endl;
    printTree(root);

    // move nodes (clock-wise rotation)
    newRoot->right = root;
    root->left = midSubtree;

    // update height of node (bottom to top)
    updateHeight(root);
    updateHeight(newRoot);

    cout << "After Right Rotation:" << endl;
    printTree(newRoot);

    return newRoot;
}

// left rotation (fixes RR case)
Node *leftRotate(Node *root)
{
    Node *newRoot = root->right;
    Node *midSubtree = newRoot->left;

    cout << "\nBefore Left Rotation:" << endl;
    cout << "Root BF: " << getBalance(root)
         << ", Right Child BF: " << getBalance(newRoot) << endl;
    printTree(root);

    // move nodes (anti-clock-wise rotation)
    newRoot->left = root;
    root->right = midSubtree;

    // update height of node (bottom to top)
    updateHeight(root);
    updateHeight(newRoot);

    cout << "After Left Rotation:" << endl;
    printTree(newRoot);

    return newRoot;
}

Node *insert(Node *root, int value)
{
    if (root == NULL)
    {
        return createNode(value);
    }

    if (value < root->data)
    {
        root->left = insert(root->left, value);
    }
    else if (value > root->data)
    {
        root->right = insert(root->right, value);
    }
    else
    {
        return root;
    }

    updateHeight(root);

    int balanceFactor = getBalance(root);

    // LL case
    if (balanceFactor > 1 && value < root->left->data)
    {
        cout << "\nLL Rotation performed!" << endl;
        return rightRotate(root);
    }

    // RR case
    if (balanceFactor < -1 && value > root->right->data)
    {
        cout << "\nRR Rotation performed!" << endl;
        return leftRotate(root);
    }

    // LR case
    if (balanceFactor > 1 && value > root->left->data)
    {
        cout << "\nLR Rotation performed!" << endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if (balanceFactor < -1 && value < root->right->data)
    {
        cout << "\nRL Rotation performed!" << endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// find smallest node
Node *findSmallest(Node *root)
{
    while (root->left != NULL)
    {
        root = root->left;
    }

    return root;
}

// delete node
Node *deleteNode(Node *root, int value)
{
    // value not found in tree
    if (root == NULL)
    {
        return NULL;
    }

    // searching for the node to delete
    if (value < root->data)
    {
        root->left = deleteNode(root->left, value);
    }
    else if (value > root->data)
    {
        root->right = deleteNode(root->right, value);
    }
    else
    {
        // Case 1: no children
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }

        // Case 2: only right child
        else if (root->left == NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }

        // Case 2: only left child
        else if (root->right == NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: two children
        else
        {
            Node *temp = findSmallest(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }

    // Update height after deletion
    updateHeight(root);

    int balance = getBalance(root);

    // Left-heavy
    if (balance > 1)
    {
        // LL case
        if (getBalance(root->left) >= 0)
        {
            cout << "\nLL Rotation performed during deletion!" << endl;
            return rightRotate(root);
        }

        // LR case
        cout << "\nLR Rotation performed during deletion!" << endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right-heavy
    if (balance < -1)
    {
        // RR case
        if (getBalance(root->right) <= 0)
        {
            cout << "\nRR Rotation performed during deletion!" << endl;
            return leftRotate(root);
        }

        // RL case
        cout << "\nRL Rotation performed during deletion!" << endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// inorder traversal
void inorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// preorder traversal
void preorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// postorder traversal
void postorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// level order traversal using array queue
void levelOrder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    Node *Q[100];
    int front = 0;
    int rear = -1;
    int number = 0;

    Q[++rear] = root;
    number++;

    while (number > 0)
    {
        Node *temp = Q[front++];
        number--;

        cout << temp->data << " ";

        if (temp->left != NULL)
        {
            Q[++rear] = temp->left;
            number++;
        }

        if (temp->right != NULL)
        {
            Q[++rear] = temp->right;
            number++;
        }
    }
}

// check whether the tree is AVL balanced
bool checkAVL(Node *root)
{
    if (root == NULL)
    {
        return true;
    }

    int balance = getBalance(root);

    if (balance < -1 || balance > 1)
    {
        return false;
    }

    return checkAVL(root->left) && checkAVL(root->right);
}

// destroy tree
void destroy(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    destroy(root->left);
    destroy(root->right);

    delete root;
}

int main()
{
    Node *root = NULL;

    int values[] = {
        45, 25, 65, 15, 35, 55, 75, 10, 20, 30,
        40, 50, 60, 80, 5, 8, 7, 27, 26};

    int n = 19;

    cout << "====================================" << endl;
    cout << "EMERGENCY DISPATCH MANAGEMENT SYSTEM" << endl;
    cout << "====================================" << endl;

    // inserting initial Priority IDs
    cout << "\n========== INSERTIONS ==========" << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "\nInserting: " << values[i] << endl;

        root = insert(root, values[i]);

        cout << "\nTree after inserting " << values[i] << ":" << endl;
        printTree(root);
    }

    // inserting additional Priority ID
    cout << "\n========== ADDITIONAL INSERTION ==========" << endl;

    cout << "\nInserting: 6" << endl;
    root = insert(root, 6);

    cout << "\nTree after inserting 6:" << endl;
    printTree(root);

    // deleting Priority IDs
    int deleteValues[] = {80, 75, 65, 55, 45, 35};

    cout << "\n========== DELETIONS ==========" << endl;

    for (int i = 0; i < 6; i++)
    {
        cout << "\nDeleting: " << deleteValues[i] << endl;

        root = deleteNode(root, deleteValues[i]);

        cout << "\nTree after deleting " << deleteValues[i] << ":" << endl;
        printTree(root);
    }

    // final AVL tree
    cout << "\n========== FINAL AVL TREE ==========" << endl;
    printTree(root);

    cout << "\nAVL Verification: ";

    if (checkAVL(root))
    {
        cout << "Tree is balanced." << endl;
    }
    else
    {
        cout << "Tree is NOT balanced." << endl;
    }

    // four traversals
    cout << "\n========== TRAVERSALS ==========" << endl;

    cout << "Inorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nLevel Order: ";
    levelOrder(root);

    cout << endl;

    destroy(root);

    return 0;
}
