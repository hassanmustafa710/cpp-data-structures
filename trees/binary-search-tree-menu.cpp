#include <iostream>
using namespace std;

template <typename T>
struct BstNode
{
    T item;
    BstNode<T> *leftChild;
    BstNode<T> *rightChild;
};

template <typename T>
class BinarySearchTree
{
public:
    BstNode<T> *rootNode = nullptr;

    void addElement(T val)
    {
        BstNode<T> *curr = rootNode;
        BstNode<T> *createdNode = new BstNode<T>();
        BstNode<T> *parent = nullptr;
        createdNode->item = val;
        createdNode->leftChild = nullptr;
        createdNode->rightChild = nullptr;

        if (rootNode == nullptr)
        {
            rootNode = createdNode;
            return;
        }
        while (curr != nullptr)
        {
            parent = curr;
            if (createdNode->item < curr->item)
            {
                curr = curr->leftChild;
            }
            else if (createdNode->item > curr->item)
            {
                curr = curr->rightChild;
            }
            else
            {
                cout << "Already existed!\n";
                delete createdNode;
                return;
            }
        }
        if (createdNode->item < parent->item)
        {
            parent->leftChild = createdNode;
        }
        else if (createdNode->item > parent->item)
        {
            parent->rightChild = createdNode;
        }
        else
        {
            cout << "Invalid\n";
            return;
        }
    }

    void printInOrder(BstNode<T> *curr)
    {
        if (curr == nullptr)
        {
            return;
        }
        printInOrder(curr->leftChild);
        cout << curr->item << " ";
        printInOrder(curr->rightChild);
    }

    void printInOrder()
    {
        printInOrder(rootNode);
    }

    void printPreOrder(BstNode<T> *curr)
    {
        if (curr == nullptr)
        {
            return;
        }
        cout << curr->item << " ";
        printPreOrder(curr->leftChild);
        printPreOrder(curr->rightChild);
    }

    void printPreOrder()
    {
        printPreOrder(rootNode);
    }

    void printPostOrder(BstNode<T> *curr)
    {
        if (curr == nullptr)
        {
            return;
        }
        printPostOrder(curr->leftChild);
        printPostOrder(curr->rightChild);
        cout << curr->item << " ";
    }

    void printPostOrder()
    {
        printPostOrder(rootNode);
    }

    BstNode<T> *addElementRecursive(BstNode<T> *curr, T val)
    {
        if (curr == nullptr)
        {
            BstNode<T> *createdNode = new BstNode<T>();
            createdNode->item = val;
            createdNode->leftChild = nullptr;
            createdNode->rightChild = nullptr;
            return createdNode;
        }
        if (val < curr->item)
            curr->leftChild = addElementRecursive(curr->leftChild, val);
        else if (val > curr->item)
            curr->rightChild = addElementRecursive(curr->rightChild, val);
        else
            cout << "Already existed\n";

        return curr;
    }

    int getLeafCount(BstNode<T> *curr, int &totalLeaves)
    {
        if (curr == nullptr)
        {
            return 0;
        }
        if (curr->leftChild == nullptr && curr->rightChild == nullptr)
        {
            totalLeaves++;
            return 1;
        }
        getLeafCount(curr->leftChild, totalLeaves);
        getLeafCount(curr->rightChild, totalLeaves);

        return totalLeaves;
    }

    BstNode<T> *findNode(T key)
    {
        BstNode<T> *curr = rootNode;
        while (curr != nullptr)
        {
            if (key < curr->item)
            {
                curr = curr->leftChild;
            }
            else if (key > curr->item)
            {
                curr = curr->rightChild;
            }
            else
            {
                cout << "Node Found\n";
                return curr;
            }
        }
        cout << "Node not found\n";
        return nullptr;
    }

    int getNodeCount(BstNode<T> *curr, int &totalNodes)
    {
        if (curr == nullptr)
        {
            return 0;
        }
        totalNodes++;
        getNodeCount(curr->leftChild, totalNodes);
        getNodeCount(curr->rightChild, totalNodes);
        return totalNodes;
    }

    void printPreOrderRightFirst(BstNode<T> *curr)
    {
        if (curr == nullptr)
            return;

        cout << curr->item << " ";
        printPreOrderRightFirst(curr->rightChild);
        printPreOrderRightFirst(curr->leftChild);
    }

    void printInOrderRightFirst(BstNode<T> *curr)
    {
        if (curr == nullptr)
            return;

        printInOrderRightFirst(curr->rightChild);
        cout << curr->item << " ";
        printInOrderRightFirst(curr->leftChild);
    }

    void printPostOrderRightFirst(BstNode<T> *curr)
    {
        if (curr == nullptr)
            return;

        printPostOrderRightFirst(curr->rightChild);
        printPostOrderRightFirst(curr->leftChild);
        cout << curr->item << " ";
    }

    BstNode<T> *getLargestNode()
    {
        BstNode<T> *largestNode = new BstNode<T>();
        largestNode->item = 0;
        largestNode->leftChild = nullptr;
        largestNode->rightChild = nullptr;
        BstNode<T> *curr = rootNode;
        while (curr != nullptr)
        {
            if (curr->item > largestNode->item)
            {
                largestNode = curr;
                curr = curr->rightChild;
            }
        }
        return largestNode;
    }
};

int main()
{
    BinarySearchTree<int> *bst = new BinarySearchTree<int>();

    bst->addElement(50);
    bst->addElement(30);
    bst->addElement(70);
    bst->addElement(20);
    bst->addElement(40);
    bst->addElement(60);
    bst->addElement(80);
    bst->addElement(10);
    bst->addElement(35);
    bst->addElement(65);

    int menuOption;
    int inputVal;
    do
    {
        cout << "\n========== BST MENU ==========\n";

        cout << "\n--- Normal Traversals ---\n";
        cout << "1. Inorder (Infix)\n";
        cout << "2. Preorder (Prefix)\n";
        cout << "3. Postorder (Postfix)\n";

        cout << "\n--- Right Priority Traversals ---\n";
        cout << "4. Inorder Right Priority (RNL)\n";
        cout << "5. Preorder Right Priority (NRL)\n";
        cout << "6. Postorder Right Priority (RLN)\n";

        cout << "\n--- Other Operations ---\n";
        cout << "7. Search Node\n";
        cout << "8. Count Leaf Nodes\n";
        cout << "9. Count Total Nodes\n";
        cout << "10. Find Maximum Node\n";

        cout << "\n0. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> menuOption;
        switch (menuOption)
        {
        case 1:
            cout << "Inorder: ";
            bst->printInOrder();
            cout << endl;
            break;
        case 2:
            cout << "Preorder: ";
            bst->printPreOrder();
            cout << endl;
            break;
        case 3:
            cout << "Postorder: ";
            bst->printPostOrder();
            cout << endl;
            break;
        case 4:
            cout << "Inorder Right Priority: ";
            bst->printInOrderRightFirst(bst->rootNode);
            cout << endl;
            break;
        case 5:
            cout << "Preorder Right Priority: ";
            bst->printPreOrderRightFirst(bst->rootNode);
            cout << endl;
            break;
        case 6:
            cout << "Postorder Right Priority: ";
            bst->printPostOrderRightFirst(bst->rootNode);
            cout << endl;
            break;
        case 7:
        {
            cout << "Enter value to search: ";
            cin >> inputVal;
            BstNode<int> *locatedNode = bst->findNode(inputVal);
            if (locatedNode != nullptr)
                cout << "Node Found: " << locatedNode->item << endl;
            else
                cout << "Node Not Found!\n";
            break;
        }
        case 8:
        {
            int leafCounter = 0;
            bst->getLeafCount(bst->rootNode, leafCounter);
            cout << "Total Leafs: " << leafCounter << endl;
            break;
        }
        case 9:
        {
            int nodeCounter = 0;
            bst->getNodeCount(bst->rootNode, nodeCounter);
            cout << "Total Nodes: " << nodeCounter << endl;
            break;
        }
        case 10:
        {
            BstNode<int> *highestNode = bst->getLargestNode();
            if (highestNode != nullptr)
                cout << "Maximum Node: " << highestNode->item << endl;
            else
                cout << "Tree is Empty!\n";
            break;
        }
        case 0:
            cout << "Program Exited!\n";
            break;
        default:
            cout << "Invalid Choice! Try Again.\n";
        }
    } while (menuOption != 0);
    delete bst;

    return 0;
}
