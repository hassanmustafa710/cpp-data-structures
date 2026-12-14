#include <iostream>
#include <vector>
using namespace std;

struct node
{
    int val;
    int priority;

    node(int value, int priority) : val(value), priority(priority)
    {
    }
    node() {}
};
class heap
{
private:
    vector<node> array;

public:
    heap()
    {
    }
    node *root = nullptr;
    void insert(int value)
    {
        node newNode(value, 1);
        array.push_back(newNode); // push it then balance it
        int i = array.size() - 1; // test start from last index
        while (i > 0)
        {
            int parent = (i - 1) / 2; // this is parent of ith index so in condition comapre parent with ith array index
            if (array[parent].val >= array[i].val)
            {
                break;
            }
            else
            {
                swap(array[i], array[parent]);
            }
            i = parent; // bcz we will move to index of parent now
        }
        root = &array[0];
    }
    void swap(node &childData, node &rootData)
    {
        int temp = childData.val;
        childData.val = rootData.val;
        rootData.val = temp;
    }
    void display()
    {
        for (int i = 0; i < array.size(); i++)
        {
            cout << array[i].val << " ";
        }
    }
    int leftChild(int i)
    {
        return (2 * i) + 1;
    }
    int rightChild(int i)
    {
        return (2 * i) + 2;
    }
    void heapifyUp(vector<node> &array, int i)
    {
        while (i >= 0)
        {
            int parent = (i - 1) / 2;
            if (array[parent].val >= array[i].val)
            {
                break;
            }
            else
            {
                swap(array[i], array[parent]);
            }
            i = parent;
        }
    }
    void heapifyDown(vector<node> &array, int i)
    {
        if (array.empty())
            return;
        array[i].val = array[array.size() - 1].val; // assign ith(to be deleted index) value to the firstindex
        array.pop_back();                           // now remove the last index
        while (i >= 0)
        {
            int parent = (i - 1) / 2;
            int leftChild = (2 * i) + 1;
            int rightChild = (2 * i) + 2;

            int largest = i; // i have to identify the largest children of parent and then swap largest with ith one if largest children is equal to largest then return the code otherwise update the i with largest
            // 8,6,5,3,1,0
            if (leftChild <= array.size() && array[leftChild].val >= array[largest].val)
            {
                largest = leftChild;
            }
            else if (rightChild <= array.size() - 1 && array[rightChild].val >= array[largest].val)
            {
                largest = rightChild;
            }
            if (i == largest)
            {
                break;
            }
            swap(array[i], array[largest]);
            i = largest;
        }
    }
    void deleteNodeByValue(int value)
    {
        int index = 0;
        for (int i = 0; i < array.size(); i++)
        {
            if (array[i].val == value)
            {
                index = i;
                break;
            }
        }
        heapifyDown(array, index);
    }
    void deleteNodeByIndex(int index)
    {
        heapifyDown(array, index);
    }
};
int main()
{
    heap *h = new heap();

    h->insert(20);
    h->insert(10);
    h->insert(30);
    h->insert(70);
    h->insert(5);

    h->display();

    cout << endl;
    h->deleteNodeByIndex(0);
    h->display();
    cout << endl;
    h->deleteNodeByValue(10);
    h->display();

    delete h;

    return 0;
}