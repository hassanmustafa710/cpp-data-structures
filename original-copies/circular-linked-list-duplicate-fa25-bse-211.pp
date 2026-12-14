#include <iostream>
using namespace std;

template <typename Type>
struct Node
{
    Type info;
    Node<Type> *link;
};

template <typename Type>
class circularLinkedList
{
public:
    Node<Type> *first = nullptr;
    Node<Type> *last = nullptr;

    // default constructor
    circularLinkedList()
    {
    }

    // adds a new node after the last node
    void appendNode(Type val)
    {
        Node<Type> *fresh = new Node<Type>();

        fresh->info = val;

        // list has no nodes yet
        if (first == nullptr)
        {
            first = fresh;
            last = fresh;
            last->link = first;
            return;
        }
        else
        {
            last->link = fresh;
            last = fresh;
            last->link = first;
            return;
        }
    }

    // adds a new node before the first node
    void prependNode(Type val)
    {
        Node<Type> *fresh = new Node<Type>();
        fresh->info = val;

        if (first == nullptr)
        {
            first = fresh;
            last = fresh;
            last->link = first;
        }
        else
        {
            fresh->link = first;
            first = fresh;       // the fresh node becomes the first node
            last->link = first;  // last node must point to the updated first node
        }
    }

    // frees every node and resets the list
    void clearAll()
    {
        Node<Type> *curr = first;
        if (first == nullptr)
            return;
        else
        {
            do
            {
                Node<Type> *doomed = curr;
                curr = curr->link; // step forward first, then free the old node, until we are back at first
                delete doomed;
            } while (curr != first);
            // finally, reset both ends to null
            first = nullptr;
            last = nullptr;
        }
    }

    // inserts val right after the node holding 'afterVal'
    void addAfterTarget(Type val, Type afterVal)
    {
        Node<Type> *fresh = new Node<Type>();
        Node<Type> *curr = first;
        fresh->info = val;

        if (first == nullptr)
            return;
        do
        {
            if (curr->info == afterVal)
            {
                if (curr == last)
                {
                    fresh->link = first; // keep the list circular
                    last = fresh;
                    curr->link = fresh;
                    return;
                }
                fresh->link = curr->link;
                curr->link = fresh;
                return;
            }
            curr = curr->link;
        } while (curr != first);
    }

    // inserts val right before the node holding 'beforeVal'
    void addBeforeTarget(Type val, Type beforeVal)
    {
        Node<Type> *fresh = new Node<Type>();
        Node<Type> *curr = first;
        Node<Type> *prev = nullptr;
        fresh->info = val;

        if (first == nullptr)
        {
            first = fresh;
            last = fresh;
            last->link = first;
            return;
        }
        do
        {
            if (curr->info == beforeVal)
            {
                if (curr == first)
                {
                    fresh->link = curr;
                    first = fresh;
                    last->link = first;
                    return;
                }
                fresh->link = curr;
                prev->link = fresh;
                return;
            }
            prev = curr;
            curr = curr->link;
        } while (curr != first);
    }

    // removes the last node
    void removeLast()
    {
        Node<Type> *curr = first;
        Node<Type> *prev = nullptr;
        do
        {
            if (curr == last) // prev holds the second-to-last node at this point
            {
                Node<Type> *doomed = curr;
                if (curr == first) // first and last are the same node, so only one node exists
                {
                    first = nullptr;
                    last = nullptr;
                    prev = nullptr;
                    delete doomed;
                    return;
                }
                prev->link = first;
                delete doomed;
                return;
            }
            prev = curr;
            curr = curr->link;
        } while (curr != first);
    }

    // removes the node that comes right after the node holding 'key'
    void removeNodeAfter(Type key)
    {
        Node<Type> *curr = first;
        Node<Type> *prev = nullptr;
        do
        {
            if (curr->info == key)
            {
                if (curr == last)
                    return;

                Node<Type> *doomed = curr->link;
                curr->link = doomed->link;
                delete doomed;
                return;
            }
            prev = curr;
            curr = curr->link;
        } while (curr != first);
    }

    // prints all values separated by spaces
    void display()
    {
        Node<Type> *curr = first;
        if (curr == nullptr) // nothing to print for an empty list
            return;
        do
        {
            cout << curr->info << " ";
            curr = curr->link;
        } while (curr != first); // stop once we loop back to the first node
    }

    // unlinks and frees one node, fixing first/last when needed
    void unlinkNode(Node<Type> *&target, Node<Type> *&prev)
    {
        Node<Type> *doomed = target;
        // only one node in the list and it is the one being removed
        if (doomed == first && doomed == last)
        {
            first = nullptr;
            last = nullptr;
            delete doomed;
            return;
        }
        prev->link = target->link;

        // adjust the ends if needed
        if (doomed == first)
        {
            first = doomed->link;
        }
        if (doomed == last)
            last = prev;

        delete doomed;
    }

    // returns how many nodes are in the list
    int length()
    {
        int total = 0;
        if (first == nullptr)
            return total;
        Node<Type> *temp = first;
        do
        {
            total++;
            temp = temp->link;
        } while (temp != first);
        return total;
    }

    // removes every node whose value is even
    void removeEvenValues()
    {
        Node<Type> *curr = first;
        Node<Type> *prev = last;
        int total = length();

        for (int i = 0; i < total; i++)
        {
            if (curr->info % 2 == 0) // even value: remove it and advance,
            {                        // odd value: advance and remember the previous node
                Node<Type> *following = curr->link;
                unlinkNode(curr, prev);
                // stop if the list became empty
                if (first == nullptr)
                {
                    break;
                }
                curr = following;
            }
            else
            {
                prev = curr;
                curr = curr->link;
            }
        }
    }

    // removes every node whose value is odd
    void removeOddValues()
    {
        Node<Type> *curr = first;
        Node<Type> *prev = last;

        int total = length();

        for (int i = 0; i < total; i++)
        {
            if (curr->info % 2 != 0)
            {
                Node<Type> *following = curr->link;
                unlinkNode(curr, prev);
                if (first == nullptr) // stop if the list became empty
                {
                    break;
                }
                curr = following;
            }
            else
            {
                prev = curr;
                curr = curr->link;
            }
        }
    }

    // eliminates every k-th node until one is left, then returns its value
    int josephusSurvivor(Type k)
    {
        Type counter = 0;
        Node<Type> *curr = first;
        Node<Type> *prev = last;
        while (true)
        {
            if (first == nullptr)
            {
                return 0;
            }
            if (curr->link == curr) // node points to itself, so it is the lone survivor
            {
                return curr->info;
            }
            // example: 1,2,3,4,5,6,7
            counter++;
            if (counter == k)
            {
                Node<Type> *doomed = curr;
                curr = doomed->link; // counting restarts from the node after the k-th one
                counter = 0;         // reset the counter
                unlinkNode(doomed, prev);
            }
            else
            {
                prev = curr;
                curr = curr->link;
            }
        }
    }

    // removes the nodes sitting at even positions (2nd, 4th, ...)
    void removeEvenPositions()
    {
        Node<Type> *curr = first;
        Node<Type> *prev = last;
        int pos = 0;
        do
        {
            pos++;
            if (first == nullptr)
            {
                break;
            }
            // example: 1,2,3,4,5,6,7
            if (pos % 2 == 0)
            {
                Node<Type> *following = curr->link;
                unlinkNode(curr, prev);
                curr = following;
            }
            else
            {
                prev = curr;
                curr = curr->link;
            }

        } while (curr != first);
    }
};

int main()
{
    circularLinkedList<int> *myList = new circularLinkedList<int>();
    myList->appendNode(1);
    myList->appendNode(2);
    myList->appendNode(3);
    myList->appendNode(4);
    myList->appendNode(5);

    myList->removeEvenPositions();
    myList->display();
    return 0;
}