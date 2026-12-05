// A library stores unique book IDs in a BST. Write a complete C++ program to
// construct a BST using the values 45, 25, 65, 15, 35, 55, 75. Implement a recursive
// search() function that accepts a book ID from the user and displays whether the book
// exists in the library. Test the program with both an existing and a non-existing ID.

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

bool search(Node *root, int value)
{
    if (root == NULL)
    {
        return false;
    }

    if (root->data == value)
    {
        return true;
    }

    if (value < root->data)
    {
        return search(root->left, value);
    }

    else if (value > root->data)
    {
        return search(root->right, value);
    }

    return false;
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
    Node *bookID = NULL;

    bookID = insert(bookID, 45);
    bookID = insert(bookID, 25);
    bookID = insert(bookID, 65);
    bookID = insert(bookID, 15);
    bookID = insert(bookID, 35);
    bookID = insert(bookID, 55);
    bookID = insert(bookID, 75);

    cout << "\n--- Binary Search Tree ---\n";
    display(bookID);

    int id;
    cout << "\nEnter book id to search: ";
    cin >> id;

    if (search(bookID, id))
    {
        cout << "Book with id " << id << " found!" << endl;
    }
    else
    {
        cout << "Book not found!" << endl;
    }

    destroy(bookID);

    return 0;
}