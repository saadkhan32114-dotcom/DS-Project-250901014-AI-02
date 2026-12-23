#ifndef AVL_TREE_HPP
#define AVL_TREE_HPP

#include "incident_store.hpp"
#include <algorithm>

// AVL Tree: self-balancing binary search tree ordered by record ID
class AVLTree : public IncidentStore
{
private:
    struct Node
    {
        EmergencyRecord data;
        Node* left = nullptr;
        Node* right = nullptr;
        int height = 1;
        explicit Node(const EmergencyRecord& record) : data(record) {}
    };

    Node* root = nullptr;
    std::size_t count = 0;

    static int heightOf(const Node* n) { return n ? n->height : 0; }
    static int balanceOf(const Node* n) { return heightOf(n->left) - heightOf(n->right); }
    static void updateHeight(Node* n)
    {
        n->height = 1 + std::max(heightOf(n->left), heightOf(n->right));
    }

    Node* rotateRight(Node* y)
    {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        stats.rotations++;
        return x;
    }

    Node* rotateLeft(Node* x)
    {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        stats.rotations++;
        return y;
    }

    Node* rebalance(Node* n)
    {
        updateHeight(n);
        int balance = balanceOf(n);

        if (balance > 1)
        {
            if (balanceOf(n->left) < 0)              // LR case
                n->left = rotateLeft(n->left);
            return rotateRight(n);                   // LL case
        }
        if (balance < -1)
        {
            if (balanceOf(n->right) > 0)             // RL case
                n->right = rotateRight(n->right);
            return rotateLeft(n);                    // RR case
        }
        return n;
    }

    Node* insertNode(Node* n, const EmergencyRecord& record, bool& inserted)
    {
        if (!n)
        {
            inserted = true;
            return new Node(record);
        }

        stats.comparisons++;
        if (record.recordID < n->data.recordID)
            n->left = insertNode(n->left, record, inserted);
        else if (record.recordID > n->data.recordID)
            n->right = insertNode(n->right, record, inserted);
        else
            return n;                                // duplicate

        return rebalance(n);
    }

    // Unlinks the smallest node of a subtree and returns the new subtree root
    Node* detachMin(Node* n, Node*& smallest)
    {
        if (!n->left)
        {
            smallest = n;
            return n->right;
        }
        n->left = detachMin(n->left, smallest);
        return rebalance(n);
    }

    Node* removeNode(Node* n, int id, bool& removed)
    {
        if (!n)
            return nullptr;

        stats.comparisons++;
        if (id < n->data.recordID)
            n->left = removeNode(n->left, id, removed);
        else if (id > n->data.recordID)
            n->right = removeNode(n->right, id, removed);
        else
        {
            removed = true;
            Node* left = n->left;
            Node* right = n->right;
            delete n;

            if (!right)
                return left;

            Node* successor = nullptr;
            right = detachMin(right, successor);
            successor->left = left;
            successor->right = right;
            return rebalance(successor);
        }
        return rebalance(n);
    }

    static void destroy(Node* n)
    {
        if (!n)
            return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    static std::size_t calculateStringBytes(const Node* n)
{
    if (!n)
        return 0;

    return n->data.stringDataBytes() +
           calculateStringBytes(n->left) +
           calculateStringBytes(n->right);
}

public:
    AVLTree() = default;
    ~AVLTree() override { destroy(root); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    const char* name() const override { return "AVL Tree"; }

    bool insert(const EmergencyRecord& record) override
    {
        bool inserted = false;
        root = insertNode(root, record, inserted);
        if (inserted)
            count++;
        return inserted;
    }

    EmergencyRecord* find(int id) override
    {
        Node* n = root;
        while (n)
        {
            stats.comparisons++;
            if (id == n->data.recordID)
                return &n->data;
            n = id < n->data.recordID ? n->left : n->right;
        }
        return nullptr;
    }

    bool remove(int id) override
    {
        bool removed = false;
        root = removeNode(root, id, removed);
        if (removed)
            count--;
        return removed;
    }

    std::size_t size() const override { return count; }
    std::size_t memoryUsageBytes() const override
{
    return count * sizeof(Node) + calculateStringBytes(root);
}
    int height() const { return heightOf(root); }

    const char* insertComplexity() const override { return "O(log n)"; }
    const char* searchComplexity() const override { return "O(log n)"; }
    const char* updateComplexity() const override { return "O(log n) search + O(1) update"; }
    const char* deleteComplexity() const override { return "O(log n)"; }
};

#endif
