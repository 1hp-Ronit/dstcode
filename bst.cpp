#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* left;
    Node* right;

    Node(int val)
    {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

// INSERT
void insert(Node*& root, int val)
{
    if (root == nullptr)
    {
        root = new Node(val);
        return;
    }

    if (val < root->data)
        insert(root->left, val);
    else if (val > root->data)
        insert(root->right, val);
}

// SEARCH
bool search(Node* root, int val)
{
    if (root == nullptr)
        return false;

    if (root->data == val)
        return true;

    if (val < root->data)
        return search(root->left, val);

    return search(root->right, val);
}

// DISPLAY (Inorder)
void inorder(Node* root)
{
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node* root)
{
    if(root==NULL)
        return;

    cout<<root->data<<" ";

    preorder(root->left);

    preorder(root->right);
}

void postorder(Node* root)
{
    if(root==NULL)
        return;

    postorder(root->left);

    postorder(root->right);

    cout<<root->data<<" ";
}
// DELETE
void deleteNode(Node*& root, int val)
{
    if (root == nullptr)
        return;

    if (val < root->data)
    {
        deleteNode(root->left, val);
    }
    else if (val > root->data)
    {
        deleteNode(root->right, val);
    }
    else
    {
        // No left child
        if (root->left == nullptr)
        {
            Node* temp = root;
            root = root->right;
            delete temp;
        }

        // No right child
        else if (root->right == nullptr)
        {
            Node* temp = root;
            root = root->left;
            delete temp;
        }

        // Two children
        else
        {
            Node* successor = root->right;

            while (successor->left != nullptr)
                successor = successor->left;

            root->data = successor->data;

            deleteNode(root->right, successor->data);
        }
    }
}

int main()
{
    Node* root = nullptr;

    insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);

    cout << "Inorder: ";
    inorder(root);

    cout << "\n";

    if (search(root, 40))
        cout << "40 Found\n";
    else
        cout << "40 Not Found\n";

    deleteNode(root, 20);
    deleteNode(root, 30);
    deleteNode(root, 50);

    cout << "After Deletion: ";
    inorder(root);

    cout << endl;
}