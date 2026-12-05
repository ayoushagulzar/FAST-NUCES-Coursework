// A university stores student roll numbers in a Binary Search Tree to maintain them
// efficiently. Write a C++ program to insert the following roll numbers into a BST in the
// given order: 50, 30, 70, 20, 40, 60, 80. After constructing the BST, insert a new roll
// number entered by the user and display the updated tree using Inorder Traversal.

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

// inorder traversal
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

void destroy(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    // destroy left and right subtree recursively until root == NULL
    destroy(root->left);
    destroy(root->right);

    delete root;
}

int main()
{
    Node *rollNo = NULL;
    rollNo = insert(rollNo, 50);
    rollNo = insert(rollNo, 30);
    rollNo = insert(rollNo, 70);
    rollNo = insert(rollNo, 20);
    rollNo = insert(rollNo, 40);
    rollNo = insert(rollNo, 60);
    rollNo = insert(rollNo, 80);

    int newRollNo;
    cout << "Enter a new roll no: ";
    cin >> newRollNo;
    rollNo = insert(rollNo, newRollNo);

    cout << "\n--- Binary Search Tree ---\n";
    display(rollNo);
    destroy(rollNo);

    return 0;
}