#pragma once

#include <ostream>

using namespace std;

// Priority queue implemented with a singly linked list.
// A smaller priority number is served first. Elements with the same
// priority stay in the order in which they arrived (first in, first out).
// It is a template, so it can hold any type (here it holds Customer).
template <typename QueueElement>
class Queue
{
public:
    // Start with an empty queue: no nodes and size 0
    Queue() : myFront(nullptr), myBack(nullptr), mySize(0) {}

    // Delete every node so no memory is leaked
    ~Queue()
    {
        while (!empty())
            dequeue();
    }

    // Copying is not allowed: two queues would share the same nodes
    // and both would try to delete them
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // True when nobody is waiting
    bool empty() const
    {
        return myFront == nullptr;
    }

    // Number of waiting elements
    int size() const
    {
        return mySize;
    }

    // Insert a value according to its priority.
    // A smaller number means it is served earlier.
    void enqueue(const QueueElement& value, int priority = 0)
    {
        // Create the new node on the heap
        Node* newptr = new Node(value, priority);

        if (empty())
        {
            // Case 1: empty queue, the node is both first and last
            myFront = myBack = newptr;
        }
        else if (priority >= myBack->priority)
        {
            // Case 2: goes at the end (the usual case, O(1))
            myBack->next = newptr;
            myBack = newptr;
        }
        else if (priority < myFront->priority)
        {
            // Case 3: goes at the front (O(1))
            newptr->next = myFront;
            myFront = newptr;
        }
        else
        {
            // Case 4: goes in the middle (O(n)).
            // Move forward while the next node has a smaller or equal
            // priority number, so the new node goes behind elements with
            // the same priority and keeps arrival order.
            Node* pred = myFront;

            while (pred->next->priority <= priority)
                pred = pred->next;

            newptr->next = pred->next;
            pred->next = newptr;
        }

        mySize++;
    }

    // Return a copy of the first element without removing it.
    // An empty queue gives a default-constructed element.
    QueueElement front() const
    {
        if (empty())
            return QueueElement();

        return myFront->data;
    }

    // Remove the first element (O(1))
    void dequeue()
    {
        if (empty())
            return;

        // Keep the old first node so it can be deleted after moving on
        Node* temp = myFront;
        myFront = myFront->next;

        delete temp;

        // If the queue became empty, the back pointer must be cleared too
        if (myFront == nullptr)
            myBack = nullptr;

        mySize--;
    }

    // Write every element, from front to back, one per line.
    // Uses operator<< of the element type.
    void display(ostream& out) const
    {
        Node* current = myFront;

        while (current != nullptr)
        {
            out << current->data << "\n";
            current = current->next;
        }
    }

    // Visit every customer from front to back
    // (used for saving the queue to a file)
    template <typename Action>
    void forEach(Action action) const
    {
        for (Node* current = myFront; current != nullptr; current = current->next)
            action(current->data);
    }

private:
    // One node of the linked list
    struct Node
    {
        QueueElement data;   // the stored element
        int priority;        // smaller number = served earlier
        Node* next;          // the node behind this one

        Node(const QueueElement& d, int p)
            : data(d), priority(p), next(nullptr) {
        }
    };

    Node* myFront;   // first node, served next
    Node* myBack;    // last node, makes adding at the end fast
    int mySize;      // number of nodes in the queue
};
