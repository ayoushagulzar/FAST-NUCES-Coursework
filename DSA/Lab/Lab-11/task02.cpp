/*
A social media platform maintains a network of users. Whenever two users become friends,
a connection is established between their profiles. Similarly, users can unfriend each other.
Develop a C++ application that:
    1. Stores user connections using linked lists.
    2. Allows adding and removing friendships.
    3. Displays all friends of a particular user.
    4. Identifies the user having the largest friend network.
    5. Displays all users and their respective friends.
*/

#include <iostream>
using namespace std;

const int V = 6;

struct Node
{
    int vertex;
    Node *next;
};

Node *head[V] = {NULL}; // intializing linked list

void addFriendship(int v1, int v2)
{
    Node *newNode = new Node;
    newNode->vertex = v2;
    newNode->next = head[v1];
    head[v1] = newNode;

    Node *newNode2 = new Node;
    newNode2->vertex = v1;
    newNode2->next = head[v2];
    head[v2] = newNode2;

    cout << "Friendship added successfully!\n";
}

void removeFriendship(int v1, int v2)
{
    Node *temp = head[v1];
    Node *prev = NULL;

    while (temp != NULL)
    {
        if (temp->vertex == v2)
        {
            if (prev == NULL)
                head[v1] = temp->next;
            else
                prev->next = temp->next;

            delete temp;
            break;
        }

        prev = temp;
        temp = temp->next;
    }

    temp = head[v2];
    prev = NULL;

    while (temp != NULL)
    {
        if (temp->vertex == v1)
        {
            if (prev == NULL)
                head[v2] = temp->next;
            else
                prev->next = temp->next;

            delete temp;
            break;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Friendship removed successfully!\n";
}

void displayFriends(int v1)
{
    cout << "\nFriends of User " << v1 + 1 << ": ";

    Node *temp = head[v1];

    if (temp == NULL)
    {
        cout << "No friends";
    }

    while (temp != NULL)
    {
        cout << temp->vertex + 1 << " ";
        temp = temp->next;
    }

    cout << endl;
}

void largestNetwork()
{
    int maxFriends = -1;
    int user = 0;

    for (int i = 0; i < V; i++)
    {
        int count = 0;
        Node *temp = head[i];

        while (temp != NULL)
        {
            count++;
            temp = temp->next;
        }

        if (count > maxFriends)
        {
            maxFriends = count;
            user = i;
        }
    }

    cout << "\nUser with largest friend network: " << user + 1 << endl;
    cout << "Number of friends: " << maxFriends << endl;
}

void displayAll()
{
    cout << "\n===== ALL USERS AND THEIR FRIENDS =====\n";

    for (int i = 0; i < V; i++)
    {
        cout << "User " << i + 1 << " -> ";

        Node *temp = head[i];

        if (temp == NULL)
            cout << "No friends";

        while (temp != NULL)
        {
            cout << temp->vertex + 1 << " ";
            temp = temp->next;
        }

        cout << endl;
    }
}

int main()
{
    int choice, v1, v2;

    do
    {
        cout << "\n===== SOCIAL MEDIA NETWORK =====\n";
        cout << "1. Add Friendship\n";
        cout << "2. Remove Friendship\n";
        cout << "3. Display Friends of a User\n";
        cout << "4. User with Largest Friend Network\n";
        cout << "5. Display All Users and Friends\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter two users (1-6): ";
            cin >> v1 >> v2;

            if (v1 >= 1 && v1 <= V && v2 >= 1 && v2 <= V && v1 != v2)
            {
                addFriendship(v1 - 1, v2 - 1);
            }
            else
                cout << "Invalid user numbers!\n";

            break;

        case 2:
            cout << "Enter two users (1-6): ";
            cin >> v1 >> v2;

            if (v1 >= 1 && v1 <= V && v2 >= 1 && v2 <= V && v1 != v2)
            {
                removeFriendship(v1 - 1, v2 - 1);
            }
            else
                cout << "Invalid user numbers!\n";

            break;

        case 3:
            cout << "Enter user number (1-6): ";
            cin >> v1;

            if (v1 >= 1 && v1 <= V)
                displayFriends(v1 - 1);
            else
                cout << "Invalid user number!\n";

            break;

        case 4:
            largestNetwork();
            break;

        case 5:
            displayAll();
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
