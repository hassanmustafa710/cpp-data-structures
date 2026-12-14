#include <iostream>
using namespace std;

template <typename T>
class DoublyLinkedList
{
private:
    // One element = one list entry, with links in both directions
    struct Element
    {
        T data;
        Element *forward;
        Element *backward;
    };

    Element *front;
    Element *back;
    int length;

    // Creates a new element and initializes its fields
    Element *makeElement(T item)
    {
        Element *e = new Element();
        e->data = item;
        e->forward = nullptr;
        e->backward = nullptr;
        return e;
    }

    // Finds the first matching element, or returns nullptr if not found
    Element *lookup(T target)
    {
        Element *walker = front;
        while (walker != nullptr)
        {
            if (walker->data == target)
                return walker;
            walker = walker->forward;
        }
        return nullptr;
    }

    // Detaches an element from the list and frees its memory
    void eraseElement(Element *e)
    {
        if (e->backward != nullptr)
            e->backward->forward = e->forward;
        else
            front = e->forward; // e was the first element

        if (e->forward != nullptr)
            e->forward->backward = e->backward;
        else
            back = e->backward; // e was the last element

        delete e;
        length--;
    }

    // Places a new element immediately before "anchor"
    void placeBefore(Element *anchor, Element *fresh)
    {
        fresh->forward = anchor;
        fresh->backward = anchor->backward;

        if (anchor->backward != nullptr)
            anchor->backward->forward = fresh;
        else
            front = fresh;

        anchor->backward = fresh;
        length++;
    }

public:
    // Simple singly linked list element (used for the conversion demo)
    struct SingleElement
    {
        T data;
        SingleElement *forward;
    };

    DoublyLinkedList()
    {
        front = nullptr;
        back = nullptr;
        length = 0;
    }

    ~DoublyLinkedList()
    {
        clearAll();
    }

    void pushBack(T item)
    {
        Element *e = makeElement(item);
        if (back == nullptr)
        {
            front = e;
            back = e;
        }
        else
        {
            e->backward = back;
            back->forward = e;
            back = e;
        }
        length++;
    }

    void printForward()
    {
        if (front == nullptr)
        {
            cout << "(list is empty)";
            return;
        }
        Element *walker = front;
        while (walker != nullptr)
        {
            cout << walker->data << " ";
            walker = walker->forward;
        }
    }

    // Prints the list from back to front without modifying front/back
    void printBackward()
    {
        if (back == nullptr)
        {
            cout << "(list is empty)";
            return;
        }
        Element *walker = back;
        while (walker != nullptr)
        {
            cout << walker->data << " ";
            walker = walker->backward;
        }
    }

    // Inserts a new item before the target; returns false if the target is not found
    bool insertAhead(T target, T item)
    {
        Element *anchor = lookup(target);
        if (anchor == nullptr)
            return false;

        placeBefore(anchor, makeElement(item));
        return true;
    }

    bool eraseValue(T target)
    {
        Element *e = lookup(target);
        if (e == nullptr)
            return false;
        eraseElement(e);
        return true;
    }

    // Removes the element immediately before the target's element
    bool eraseBefore(T target)
    {
        Element *e = lookup(target);
        if (e == nullptr || e->backward == nullptr)
            return false; // target not found, or nothing exists before it
        eraseElement(e->backward);
        return true;
    }

    // Removes the element immediately after the target's element
    bool eraseAfter(T target)
    {
        Element *e = lookup(target);
        if (e == nullptr || e->forward == nullptr)
            return false;
        eraseElement(e->forward);
        return true;
    }

    void clearAll()
    {
        while (front != nullptr)
        {
            Element *victim = front;
            front = front->forward;
            delete victim;
        }
        back = nullptr;
        length = 0;
    }

    bool has(T target)
    {
        return lookup(target) != nullptr;
    }

    bool hasBoth(T targetA, T targetB)
    {
        return has(targetA) && has(targetB);
    }

    // Reverses the list in place by exchanging both links of every element
    void invert()
    {
        Element *walker = front;
        while (walker != nullptr)
        {
            Element *savedForward = walker->forward;
            walker->forward = walker->backward;
            walker->backward = savedForward;
            walker = savedForward; // move on along the old forward link
        }
        Element *savedFront = front;
        front = back;
        back = savedFront;
    }

    // Swaps only the stored data (links stay the same)
    bool exchangeData(T targetA, T targetB)
    {
        Element *x = lookup(targetA);
        Element *y = lookup(targetB);
        if (x == nullptr || y == nullptr)
            return false;
        T holder = x->data;
        x->data = y->data;
        y->data = holder;
        return true;
    }

    // Swaps the entire elements (links change, data stays with its element)
    bool exchangeElements(T targetA, T targetB)
    {
        Element *x = lookup(targetA);
        Element *y = lookup(targetB);
        if (x == nullptr || y == nullptr || x == y)
            return false;

        // Make sure "x" always comes before "y" in the list,
        // so only one ordering needs to be handled
        Element *probe = x;
        while (probe != nullptr && probe != y)
            probe = probe->forward;
        if (probe == nullptr) // y was not found after x, so y comes first
        {
            Element *holder = x;
            x = y;
            y = holder;
        }

        Element *xBefore = x->backward;
        Element *xAfter = x->forward;
        Element *yBefore = y->backward;
        Element *yAfter = y->forward;

        if (xAfter == y)
        {
            // Adjacent case: xBefore <-> y <-> x <-> yAfter
            y->backward = xBefore;
            y->forward = x;
            x->backward = y;
            x->forward = yAfter;
        }
        else
        {
            // Non-adjacent case: each element takes the other's position
            x->backward = yBefore;
            x->forward = yAfter;
            y->backward = xBefore;
            y->forward = xAfter;

            if (xAfter != nullptr)
                xAfter->backward = y;
            if (yBefore != nullptr)
                yBefore->forward = x;
        }

        // Reconnect the outer neighbours to the swapped elements and fix front/back
        if (xBefore != nullptr)
            xBefore->forward = y;
        else
            front = y;

        if (yAfter != nullptr)
            yAfter->backward = x;
        else
            back = x;

        return true;
    }

    // Builds a new doubly linked list from a singly linked list
    DoublyLinkedList *buildFromSingly(SingleElement *startPoint)
    {
        DoublyLinkedList *output = new DoublyLinkedList();
        SingleElement *walker = startPoint;
        while (walker != nullptr)
        {
            output->pushBack(walker->data);
            walker = walker->forward;
        }
        return output;
    }

    void startMenu()
    {
        int option = -1;
        T item, target, targetA, targetB;

        do
        {
            cout << "\n\n------------- DOUBLY LINKED LIST -------------\n";
            cout << " 1) Add at end              2) Display list\n";
            cout << " 3) Insert before value     4) Remove value\n";
            cout << " 5) Clear list              6) Remove before value\n";
            cout << " 7) Remove after value      8) Search value\n";
            cout << " 9) Display reversed       10) Reverse list\n";
            cout << "11) Check two values       12) Swap two nodes\n";
            cout << "13) Singly -> Doubly demo  14) Swap values only\n";
            cout << " 0) Exit\n";
            cout << "----------------------------------------------\n";
            cout << "Choice: ";
            cin >> option;

            switch (option)
            {
            case 1:
                cout << "Value: ";
                cin >> item;
                pushBack(item);
                break;
            case 2:
                printForward();
                break;
            case 3:
                cout << "Insert before which value: ";
                cin >> target;
                cout << "New value: ";
                cin >> item;
                if (!insertAhead(target, item))
                    cout << "Target not found\n";
                break;
            case 4:
                cout << "Which value to remove: ";
                cin >> target;
                if (!eraseValue(target))
                    cout << "Value not found\n";
                break;
            case 5:
                clearAll();
                cout << "List cleared\n";
                break;
            case 6:
                cout << "Remove the node before which value: ";
                cin >> target;
                if (!eraseBefore(target))
                    cout << "Nothing to remove\n";
                break;
            case 7:
                cout << "Remove the node after which value: ";
                cin >> target;
                if (!eraseAfter(target))
                    cout << "Nothing to remove\n";
                break;
            case 8:
                cout << "Value to search for: ";
                cin >> target;
                if (has(target))
                    cout << "Found\n";
                else
                    cout << "Not found\n";
                break;
            case 9:
                printBackward();
                break;
            case 10:
                invert();
                break;
            case 11:
                cout << "First value: ";
                cin >> targetA;
                cout << "Second value: ";
                cin >> targetB;
                if (hasBoth(targetA, targetB))
                    cout << "Both values exist\n";
                else
                    cout << "Both values were not found\n";
                break;
            case 12:
                cout << "First value: ";
                cin >> targetA;
                cout << "Second value: ";
                cin >> targetB;
                if (!exchangeElements(targetA, targetB))
                    cout << "Swap failed\n";
                break;
            case 13:
            {
                // Manually build a small singly linked list of four elements
                SingleElement e1, e2, e3, e4;
                e1.data = 10;
                e2.data = 20;
                e3.data = 30;
                e4.data = 40;
                e1.forward = &e2;
                e2.forward = &e3;
                e3.forward = &e4;
                e4.forward = nullptr;

                cout << "Singly: ";
                SingleElement *walker = &e1;
                while (walker != nullptr)
                {
                    cout << walker->data << " ";
                    walker = walker->forward;
                }

                DoublyLinkedList *converted = buildFromSingly(&e1);
                cout << "\nDoubly: ";
                converted->printForward();
                cout << "\nDoubly (reverse): ";
                converted->printBackward();
                cout << endl;
                delete converted;
                break;
            }
            case 14:
                cout << "First value: ";
                cin >> targetA;
                cout << "Second value: ";
                cin >> targetB;
                if (!exchangeData(targetA, targetB))
                    cout << "Swap failed\n";
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid option\n";
            }
        } while (option != 0);
    }
};

int main()
{
    DoublyLinkedList<int> myList;
    myList.startMenu();
    return 0;
}