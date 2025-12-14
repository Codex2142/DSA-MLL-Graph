#include "Tree.h"
using namespace std;

int main()
{
    adrNode root = nullptr;

    int x[9] = {5, 3, 9, 10, 4, 7, 1, 8, 6};

    cout << "===============================================\n";
    for (int i = 0; i < 9; i++)
        cout << x[i] << " ";

    // insert BST
    for (int i = 0; i < 9; i++)
    {
        adrNode p = newNode(x[i]);
        insertNode(root, p);
    }

    // Pre-Oreder
    cout << "\n\nPre Order\t\t: ";
    printPreOrder(root);

    // Descendent
    cout << "\n\nDescendent of Node 9\t: ";
    printDescendant(root, 9);

    // sum
    cout << "\n\nSum of BST Info\t\t: ";
    cout << sumNode(root);

    // count leaves
    cout << "\n\nNumber of Leaves\t: ";
    cout << countLeaves(root);

    // max depth
    cout << "\n\nHeight of Tree\t\t: ";
    cout << heightTree(root);

    cout << "\n=============================================\n";

    return 0;
}