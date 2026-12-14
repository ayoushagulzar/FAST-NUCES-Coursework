/*
A hospital maintains patient records using an AVL Tree. Each patient is assigned a unique
Emergency ID. The system must maintain patient records in sorted order while ensuring
efficient searching.

Requirements:
1. Insert the following patient IDs in the given order:
     45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5
2. After every insertion:
      Display the balance factor of each affected node.
      Identify whether the tree requires LL, RR, LR, or RL rotation.
      Perform the required rotation.
3. Delete patient IDs 75, 65, 55 sequentially.
4. After each deletion, check whether rebalancing is required.
5. Display the final AVL Tree using inorder and level-order traversal.

Challenge: Maintain the AVL property after every deletion, not just insertion.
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
    {
        return 0;
    }
    return root->height;
}

int getBalance(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    return getHeight(root->left) - getHeight(root->right);
}

// update height of a node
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

Node *createNode(int value)
{
    Node *newNode = new Node;
    newNode->data = value;
    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// right rotation (LL)
Node *rightRotate(Node *root)
{
    Node *newRoot = root->left;
    Node *midSubtree = newRoot->right;

    newRoot->right = root;
    root->left = midSubtree;

    updateHeight(root);
    updateHeight(newRoot);
     
    return newRoot;
}

// left rotation (RR)
Node *leftRotate(Node *root)
{
    Node *newRoot = root->right;
    Node *midSubtree = newRoot->left;

    newRoot->left = root;
    root->right = midSubtree;

    updateHeight(root);
    updateHeight(newRoot);
     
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

     // LL
     if (balanceFactor > 1 && value < root->left->data)
     {
         cout << "LL Rotation performed at Node: " << root->data << endl;
         return rightRotate(root);
     }
     
     // RR
     if (balanceFactor < -1 && value > root->right->data)
     {
         cout << "RR Rotation performed at Node: " << root->data << endl;
         return leftRotate(root);
     }
     
     // RL
     if (balanceFactor < -1 && value < root->right->data)
     {
         cout << "RL Rotation performed at Node: " << root->data << endl;
         root->right = rightRotate(root->right);
         return leftRotate(root);
     }
     
     // LR
     if (balanceFactor > 1 && value > root->left->data)
     {
         cout << "LR Rotation performed at Node: " << root->data << endl;
         root->left = leftRotate(root->left);
         return rightRotate(root);
     }

    return root;
}

Node *findMin(Node *root)
{
    Node *current = root;

    while (current->left != NULL)
    {
        current = current->left;
    }

    return current;
}

Node *deleteNode(Node *root, int value)
{
    if (root == NULL)
    {
        return root;
    }

    // Normal BST deletion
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
        // Node with no child
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }

        // Node with only right child
        else if (root->left == NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }

        // Node with only left child
        else if (root->right == NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }

        // Node with two children
        else
        {
            Node *temp = findMin(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
    }

    updateHeight(root);

    int balanceFactor = getBalance(root);

    // LL case
    if (balanceFactor > 1 && getBalance(root->left) >= 0)
    {
        return rightRotate(root);
    }

    // LR case
    if (balanceFactor > 1 && getBalance(root->left) < 0)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR case
    if (balanceFactor < -1 && getBalance(root->right) <= 0)
    {
        return leftRotate(root);
    }

    // RL case
    if (balanceFactor < -1 && getBalance(root->right) > 0)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void printInorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    printInorder(root->left);
    cout << root->data << " ";
    printInorder(root->right);
}

void printLevelOrder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    Node *Q[100];

    int front = 0;
    int rear = -1;
    int number = 0;

    // Enqueue root
    rear++;
    Q[rear] = root;
    number++;

    while (number > 0)
    {
        Node *current = Q[front];

        front++;
        number--;

        cout << current->data << " ";

        // Enqueue left child
        if (current->left != NULL)
        {
            rear++;
            Q[rear] = current->left;
            number++;
        }

        // Enqueue right child
        if (current->right != NULL)
        {
            rear++;
            Q[rear] = current->right;
            number++;
        }
    }
}

void displayBalanceFactors(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    displayBalanceFactors(root->left);

    cout << "Node: " << root->data
         << " BF: " << getBalance(root) << endl;

    displayBalanceFactors(root->right);
}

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

    int values[] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};

    int n = sizeof(values) / sizeof(values[0]);

    cout << "========== INSERTION ==========\n";

    for (int i = 0; i < n; i++)
    {
        root = insert(root, values[i]);

        cout << "\nAfter inserting " << values[i] << ":\n";

        displayBalanceFactors(root);
    }

    int deleteValues[] = {75, 65, 55};

    cout << "\n========== DELETION ==========\n";

    for (int i = 0; i < 3; i++)
    {
        cout << "\nDeleting: " << deleteValues[i] << endl;

        root = deleteNode(root, deleteValues[i]);

        cout << "Balance Factors:\n";
        displayBalanceFactors(root);
    }

    cout << "\n========== FINAL AVL TREE ==========\n";

    cout << "\nInorder Traversal: ";
    printInorder(root);

    cout << "\n\nLevel Order Traversal: ";
    printLevelOrder(root);

    cout << endl;

    destroy(root);

    return 0;
}
