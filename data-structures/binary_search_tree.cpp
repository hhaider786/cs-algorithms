/*
 * CS243: Data Structures and Algorithms — Assignment: Binary Search Tree
 * Information Technology University, Lahore | Fall 2022
 * Muhammad Haider Mustafa | BSCS19032
 *
 * Implements a BSTree with:
 *   insert   — O(h): standard BST insertion
 *   search   — O(h): recursive key lookup
 *   remove   — O(h): three cases — leaf, one child, two children
 *              Two-child case: replace with inorder successor (min of right subtree)
 *   inorder  — O(n): left-root-right → yields sorted sequence
 *   preorder — O(n): root-left-right
 *   postorder— O(n): left-right-root
 *
 * h = tree height (O(log n) balanced, O(n) worst case)
 */

#include <iostream>
using namespace std;

// ─── Node ─────────────────────────────────────────────────────────────────────

struct Node {
    int   data;
    Node* left;
    Node* right;
    Node(int d) : data(d), left(nullptr), right(nullptr) {}
};

// ─── BSTree ───────────────────────────────────────────────────────────────────

class BSTree {
    Node* root;

    Node* insert(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->data)       node->left  = insert(node->left,  val);
        else if (val > node->data)  node->right = insert(node->right, val);
        // Duplicate: ignore
        return node;
    }

    // Returns the node with the minimum key in a subtree (leftmost node)
    Node* minNode(Node* node) {
        while (node->left) node = node->left;
        return node;
    }

    Node* remove(Node* node, int val) {
        if (!node) return nullptr;

        if (val < node->data) {
            node->left = remove(node->left, val);
        } else if (val > node->data) {
            node->right = remove(node->right, val);
        } else {
            // Found: three cases
            if (!node->left && !node->right) {
                // Case 1: leaf — just delete
                delete node;
                return nullptr;
            } else if (!node->left) {
                // Case 2a: only right child
                Node* tmp = node->right;
                delete node;
                return tmp;
            } else if (!node->right) {
                // Case 2b: only left child
                Node* tmp = node->left;
                delete node;
                return tmp;
            } else {
                // Case 3: two children — replace with inorder successor
                Node* successor = minNode(node->right);
                node->data  = successor->data;
                node->right = remove(node->right, successor->data);
            }
        }
        return node;
    }

    Node* search(Node* node, int val) {
        if (!node || node->data == val) return node;
        if (val < node->data) return search(node->left,  val);
        return search(node->right, val);
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node* node) {
        if (!node) return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

public:
    BSTree() : root(nullptr) {}

    void insert(int val)             { root = insert(root, val); }
    bool search(int val)             { return search(root, val) != nullptr; }
    void remove(int val)             { root = remove(root, val); }
    void inorder()   { inorder(root);   cout << "\n"; }
    void preorder()  { preorder(root);  cout << "\n"; }
    void postorder() { postorder(root); cout << "\n"; }
};

// ─── Driver ───────────────────────────────────────────────────────────────────

int main() {
    BSTree bst;

    for (int v : {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45})
        bst.insert(v);

    cout << "Inorder   (sorted): "; bst.inorder();
    cout << "Preorder  (root-L-R): "; bst.preorder();
    cout << "Postorder (L-R-root): "; bst.postorder();

    cout << "\nSearch 40: " << (bst.search(40) ? "found" : "not found") << "\n";
    cout << "Search 99: " << (bst.search(99) ? "found" : "not found") << "\n";

    // Remove leaf
    bst.remove(10);
    cout << "\nAfter remove(10) [leaf]:        "; bst.inorder();

    // Remove node with one child
    bst.remove(20);
    cout << "After remove(20) [one child]:   "; bst.inorder();

    // Remove node with two children
    bst.remove(30);
    cout << "After remove(30) [two children]: "; bst.inorder();

    return 0;
}
