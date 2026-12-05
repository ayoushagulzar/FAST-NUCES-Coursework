// An online store maintains product IDs in a BST. Construct a BST by inserting 50, 30,
// 70, 20, 40, 60, 80. Write a C++ function to delete a product ID entered by the user.
// For this task, the selected product will always be a leaf node. Display the BST using
// Inorder Traversal before and after deletion.

#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;
};

Node *createNode(int value)
{
    Node *newNode = new Node;
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// BST insertion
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

    return root;
}

// Delete a leaf node
Node *deleteNode(Node *root, int value)
{
    if (root == NULL)
    {
        return NULL;
    }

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
        // Checking if the node is a leaf
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }
        else
        {
            cout << "\nNode is not leaf!" << endl;
        }
    }

    return root;
}

// Inorder Traversal
void display(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    display(root->left);
    cout << root->data << " ";
    display(root->right);
}

// Destroy BST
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

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    cout << "\nBST Before Deletion: ";
    display(root);

    int id;
    cout << "\nEnter product ID to delete: ";
    cin >> id;

    root = deleteNode(root, id);

    cout << "\nBST After Deletion: ";
    display(root);

    destroy(root);

    return 0;
}
