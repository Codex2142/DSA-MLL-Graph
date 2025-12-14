#include "tree.h"

adrNode newNode(infotype x)
{
    adrNode p = new Tree;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

adrNode findNode(adrNode root, infotype x)
{
    if (root == nullptr)
    {
        return nullptr;
    }
    if (root->info == x)
    {
        return root;
    }
    if (x < root->info)
    {
        return (findNode(root->left, x));
    }
    else
    {
        return findNode(root->right, x);
    }
}

void insertNode(adrNode &root, adrNode p)
{
    if (root == nullptr)
    {
        root = p;
        return;
    }
    if (p->info < root->info)
    {
        insertNode(root->left, p);
    }
    else
    {
        insertNode(root->right, p);
    }
}

void printPreOrder(adrNode root)
{
    if (root == nullptr)
    {
        return;
    }

    cout << root->info << " ";
    printPreOrder(root->left);
    printPreOrder(root->right);
}

void printDescendant(adrNode root, infotype x)
{
    adrNode target = findNode(root, x);
    if (target == nullptr)
    {
        return;
    }

    printPreOrder(target->left);
    printPreOrder(target->right);
}

int sumNode(adrNode root)
{
    if (root == nullptr)
    {
        return 0;
    }
    return root->info + sumNode(root->left) + sumNode(root->right);
}

int countLeaves(adrNode root)
{
    if (root == nullptr)
    {
        return 0;
    }
    if (root->left == nullptr && root->right == nullptr)
    {
        return 1;
    }
    return countLeaves(root->left) + countLeaves(root->right);
}

int heightTree(adrNode root)
{
    if (root == nullptr)
    {
        return -1;
    }
    int leftHeight = heightTree(root->left);
    int rightHeight = heightTree(root->right);
    return max(leftHeight, rightHeight) + 1;
}