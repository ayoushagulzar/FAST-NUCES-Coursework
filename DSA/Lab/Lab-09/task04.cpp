// A hospital maintains patient record IDs in a BST. Insert 50, 30, 70, 20, 40, 60.
// Implement a C++ function to delete a node that has exactly one child. The user will
// enter a value satisfying this condition. Display the Inorder Traversal before and after
// deletion, ensuring that the remaining child is correctly connected to the deleted node's
// parent.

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

// Delete node having exactly one child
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
        // Node has only right child
        if (root->left == NULL && root->right != NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }

        // Node has only left child
        else if (root->right == NULL && root->left != NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }
        else
        {
            cout << "Node does not have exactly ONE child!" << endl;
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

    cout << "\nBST Before Deletion: ";
    display(root);

    int id;
    cout << "\nEnter patient ID to delete: ";
    cin >> id;

    root = deleteNode(root, id);

    cout << "\nBST After Deletion: ";
    display(root);

    destroy(root);

    return 0;
}
