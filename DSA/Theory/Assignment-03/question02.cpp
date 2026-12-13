/*
Bilal runs “Pakistan Laptop”. His notebook is now so messy that he once sold a gaming laptop
for the price of a charger. To save his reputation, he wants to develop an AVL Tree-based system
with the following requirements:
1. Data Storage
Each laptop must be stored as a record containing:
 model (string)
 highestSellingPrice (integer, PKR)
 lowestPurchasePrice (integer, PKR)
The AVL tree must be ordered by highestSellingPrice.
Laptops with the same selling price are allowed, as different models can have the same selling
price.
Ties must be broken alphabetically by model name so that every node has a unique position.
2. Insertion
Insertion must reject a record, with an appropriate message, if:
 It has the same model and selling price as an existing record.
 Its lowestPurchasePrice is greater than its highestSellingPrice, since Bilal refuses to
enter deals that lose money.

Every successful insertion must rebalance the tree. The program must print which rotation (LL,
RR, LR, or RL) was performed.

3. Deletion
Deletion must work by selling price. It must remove all laptops with that exact
highestSellingPrice, including nodes with two children. The tree must rebalance after each
removal. The program must print how many records were deleted, or &quot;not found&quot; if no matching
records existed.
4. Range Search
The range search must take a price range and return every laptop whose highestSellingPrice falls
within the specified range. Both range boundaries must be inclusive. Results must be sorted by
selling price. Results must be sorted by selling price. If a customer enters the bounds in the
wrong order (low &gt; high), the program must swap them instead of failing. The search must skip
subtrees that cannot contain a match rather than scanning all nodes.
5. Display
A display function must show the in-order listing containing:
 Model
 Selling Price
 Purchase Price
 Each node`s height
 Each node`s balance factor
It must also display:
 Total number of records
 Overall tree height
6. Implementation Constraints
Prices must be integers to avoid floating-point comparison errors.
7. Demonstration Requirements
 Demonstrate the program with at least 12 laptops.
 Include at least two laptops with the same selling price.
 Include inputs that trigger all four rotation cases (LL, RR, LR, and RL).
 Include one rejected insertion of each kind:
o Duplicate model and selling price.
o Purchase price greater than selling price.
 Perform one range search with reversed bounds.
 Perform one deletion of a selling price shared by multiple laptops.
 Display the tree before and after each deletion.
8. Dry Run
 Provide a dry run of insertion and deletion operations in the AVL tree.

 Show all rotations step by step as required.
 The dry run must cover all 12 laptops.
*/

#include <iostream>
#include <string>
using namespace std;

class Node
{
public:
    string model;
    int highestSellingPrice;
    int lowestPurchasePrice;

    int height;

    Node *left;
    Node *right;
};

int totalRecords = 0;

Node *createNode(string model, int selling, int purchase)
{
    Node *temp = new Node;

    temp->model = model;
    temp->highestSellingPrice = selling;
    temp->lowestPurchasePrice = purchase;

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

// Compare records
// First compare selling price, then model alphabetically
int compareRecords(int price1, string model1, int price2, string model2)
{
    if (price1 < price2)
    {
        return -1;
    }
    else if (price1 > price2)
    {
        return 1;
    }
    else if (model1 < model2)
    {
        return -1;
    }
    else if (model1 > model2)
    {
        return 1;
    }

    return 0;
}

// Right rotation (fixes LL case)
Node *rightRotate(Node *root)
{
    Node *newRoot = root->left;
    Node *midSubtree = newRoot->right;

    // Move nodes
    newRoot->right = root;
    root->left = midSubtree;

    // Update height (bottom to top)
    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

// Left rotation (fixes RR case)
Node *leftRotate(Node *root)
{
    Node *newRoot = root->right;
    Node *midSubtree = newRoot->left;

    // Move nodes
    newRoot->left = root;
    root->right = midSubtree;

    // Update height (bottom to top)
    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

// search for duplicate model and selling price
bool duplicateExists(Node *root, string model, int selling)
{
    if (root == NULL)
    {
        return false;
    }

    int result = compareRecords(selling, model, root->highestSellingPrice, root->model);

    if (result == 0)
    {
        return true;
    }
    else if (result < 0)
    {
        return duplicateExists(root->left, model, selling);
    }
    else
    {
        return duplicateExists(root->right, model, selling);
    }
}

// AVL insertion
Node *insert(Node *root, string model, int selling, int purchase)
{
    // validates purchase price
    if (purchase > selling)
    {
        cout << "Insertion rejected: Purchase price cannot be greater than selling price!\n";

        return root;
    }

    // checks duplicate record
    if (duplicateExists(root, model, selling))
    {
        cout << "Insertion rejected: Duplicate model and selling price!\n";

        return root;
    }

    // Normal BST insertion
    if (root == NULL)
    {
        totalRecords++;
        cout << model << " inserted successfully!\n";

        return createNode(model, selling, purchase);
    }

    int result = compareRecords(selling, model, root->highestSellingPrice, root->model);

    if (result < 0)
    {
        root->left = insert(root->left, model, selling, purchase);
    }
    else if (result > 0)
    {
        root->right = insert(root->right, model, selling, purchase);
    }

    updateHeight(root);

    int balanceFactor = getBalance(root);

    // LL case
    if (balanceFactor > 1 &&
        compareRecords(selling, model, root->left->highestSellingPrice, root->left->model) < 0)
    {
        cout << "LL Rotation performed!\n";

        return rightRotate(root);
    }

    // RR case
    if (balanceFactor < -1 &&
        compareRecords(selling, model, root->right->highestSellingPrice, root->right->model) > 0)
    {
        cout << "RR Rotation performed!\n";

        return leftRotate(root);
    }

    // LR case
    if (balanceFactor > 1 &&
        compareRecords(selling, model, root->left->highestSellingPrice, root->left->model) > 0)
    {
        cout << "LR Rotation performed!\n";

        root->left = leftRotate(root->left);

        return rightRotate(root);
    }

    // RL case
    if (balanceFactor < -1 &&
        compareRecords(selling, model, root->right->highestSellingPrice, root->right->model) < 0)
    {
        cout << "RL Rotation performed!\n";

        root->right = rightRotate(root->right);

        return leftRotate(root);
    }

    return root;
}

Node *findSmallest(Node *root)
{
    while (root->left != NULL)
    {
        root = root->left;
    }

    return root;
}

// since we need to rebalance nodes after deletion
Node *rebalance(Node *root)
{
    if (root == NULL)
    {
        return NULL;
    }

    updateHeight(root);

    int balance = getBalance(root);

    // Left-heavy
    if (balance > 1)
    {
        // LL case
        if (getBalance(root->left) >= 0)
        {
            cout << "LL Rotation performed!\n";

            return rightRotate(root);
        }

        // LR case
        cout << "LR Rotation performed!\n";

        root->left = leftRotate(root->left);

        return rightRotate(root);
    }

    // Right-heavy
    if (balance < -1)
    {
        // RR case
        if (getBalance(root->right) <= 0)
        {
            cout << "RR Rotation performed!\n";

            return leftRotate(root);
        }

        // RL case
        cout << "RL Rotation performed!\n";

        root->right = rightRotate(root->right);

        return leftRotate(root);
    }

    return root;
}

// delete node using selling price and model
Node *deleteNode(Node *root, int selling, string model)
{
    // Node not found
    if (root == NULL)
    {
        return NULL;
    }

    // Searching for the node
    int result = compareRecords(selling, model, root->highestSellingPrice, root->model);

    if (result < 0)
    {
        root->left = deleteNode(root->left, selling, model);
    }
    else if (result > 0)
    {
        root->right = deleteNode(root->right, selling, model);
    }
    else
    {
        // Case 1: No children
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            totalRecords--;

            return NULL;
        }

        // Case 2: Only right child
        else if (root->left == NULL)
        {
            Node *temp = root->right;

            delete root;
            totalRecords--;

            return temp;
        }

        // Case 2: Only left child
        else if (root->right == NULL)
        {
            Node *temp = root->left;

            delete root;
            totalRecords--;

            return temp;
        }

        // Case 3: Two children
        else
        {
            Node *temp = findSmallest(root->right);

            // first copy successor's complete record
            root->model = temp->model;
            root->highestSellingPrice = temp->highestSellingPrice;
            root->lowestPurchasePrice = temp->lowestPurchasePrice;

            // then delete successor's original node
            root->right = deleteNode(root->right, temp->highestSellingPrice, temp->model);
        }
    }

    // rebalance nodes after deletion
    return rebalance(root);
}

// find any laptop having the given selling price
Node *findPrice(Node *root, int price)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (price < root->highestSellingPrice)
    {
        return findPrice(root->left, price);
    }
    else if (price > root->highestSellingPrice)
    {
        return findPrice(root->right, price);
    }

    return root;
}

void displayInOrder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    displayInOrder(root->left);

    cout << "Model: " << root->model
         << " | Selling Price: " << root->highestSellingPrice
         << " | Purchase Price: " << root->lowestPurchasePrice
         << " | Height: " << root->height
         << " | Balance Factor: " << getBalance(root)
         << endl;

    displayInOrder(root->right);
}

// display tree
void display(Node *root)
{
    cout << "\n--- Laptop Records ---\n";

    if (root == NULL)
    {
        cout << "Tree is empty!\n";
    }
    else
    {
        displayInOrder(root);
    }

    cout << "\nTotal records: " << totalRecords << endl;

    cout << "Overall tree height: " << getHeight(root) << endl;
}

// Search laptops in given range and displays matching laptops.
void displayRange(Node *root, int low, int high)
{
    if (root == NULL)
    {
        return;
    }

    // Check left subtree
    if (root->highestSellingPrice >= low)
    {
        displayRange(root->left, low, high);
    }

    // Check current node
    if (root->highestSellingPrice >= low &&
        root->highestSellingPrice <= high)
    {
        cout << "Model: " << root->model
             << " | Selling Price: " << root->highestSellingPrice
             << " | Purchase Price: " << root->lowestPurchasePrice
             << endl;
    }

    // Check right subtree
    if (root->highestSellingPrice <= high)
    {
        displayRange(root->right, low, high);
    }
}

// handle user's range boundaries
void searchRange(Node *root, int low, int high)
{
    // Swap if bounds are reversed
    if (low > high)
    {
        int temp = low;
        low = high;
        high = temp;

        cout << "Bounds swapped automatically!\n";
    }

    cout << "\n--- Range Search ---\n";

    displayRange(root, low, high);
}

// delete all laptops having the same selling price
Node *deleteBySellingPrice(Node *root, int price)
{
    int deletedCount = 0;

    while (true)
    {
        // find a matching laptop
        Node *target = findPrice(root, price);

        if (target == NULL)
        {
            break;
        }

        // Save model before deleting the node
        string model = target->model;

        cout << "\nBefore deleting " << model << ":\n";
        display(root);

        // delete the matching record
        root = deleteNode(root, price, model);

        deletedCount++;

        cout << "\nAfter deleting " << model << ":\n";
        display(root);
    }

    if (deletedCount == 0)
    {
        cout << "\nNot found: No laptop with selling price " << price << endl;
    }
    else
    {
        cout << "\nTotal records deleted: " << deletedCount << endl;
    }

    return root;
}

// Destroy entire tree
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

    cout << "====================================\n";
    cout << "       PAKISTAN LAPTOP SYSTEM\n";
    cout << "====================================\n";

    cout << "\n--- Inserting Laptops ---\n";

    // Inserting 12 laptops
    // This sequence triggers all four rotation cases

    root = insert(root, "Microsoft", 128000, 100000);
    root = insert(root, "Alienware", 80000, 65000);
    root = insert(root, "Dell", 80000, 60000);
    root = insert(root, "Huawei", 165000, 130000);

    root = insert(root, "HP", 52000, 40000);
    root = insert(root, "Razer", 173000, 140000);
    root = insert(root, "MSI", 154000, 120000);
    root = insert(root, "Asus", 61000, 48000);

    root = insert(root, "Lenovo", 71000, 55000);
    root = insert(root, "Acer", 69000, 50000);
    root = insert(root, "Toshiba", 145000, 110000);
    root = insert(root, "Apple", 194000, 160000);

    // Rejected duplicate insertion
    cout << "\n--- Duplicate Insertion Test ---\n";

    root = insert(root, "Dell", 80000, 55000);

    // Rejected invalid insertion
    cout << "\n--- Invalid Price Test ---\n";

    root = insert(root, "Samsung", 45000, 50000);

    // Display initial tree
    cout << "\n--- Initial AVL Tree ---\n";

    display(root);

    // Range search with reversed bounds
    cout << "\n--- Range Search Test ---\n";

    searchRange(root, 150000, 60000);

    // Delete all laptops with selling price 80000
    cout << "\n--- Deletion Test ---\n";

    root = deleteBySellingPrice(root, 80000);

    // Final tree
    cout << "\n--- Final AVL Tree ---\n";

    display(root);

    // Free memory
    destroy(root);

    return 0;
}
