#pragma once

#include <ostream>

using namespace std;
// Priority queue using a linked list
template <typename QueueElement>
class Queue
{
public:
   // Start with an empty queue
    Queue()
    {
        myFront = nullptr;
        myBack = nullptr;
        mySize = 0;
    }
    // Delete all nodes to free memory
    ~Queue()
    {
        while (!empty())
            dequeue();
    }
    // Prevent copying the queue
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Check if the queue is empty
    bool empty() const
    {
        return myFront == nullptr;
    }
    // Get the number of waiting customers
    int size() const
    {
        return mySize;
    }
    // Add a customer by priority (smaller number first)
    void enqueue(const QueueElement& value, int priority = 0)
    {
        Node* newptr = new Node(value, priority);
        // Queue is empty
        if (empty())
        {
            myFront = myBack = newptr;
        }
         // Add at the end
        else if (priority >= myBack->priority)
        {
            myBack->next = newptr;
            myBack = newptr;
        }
       // Add at the front
        else if (priority < myFront->priority)
        {
            newptr->next = myFront;
            myFront = newptr;
        }
       // Add in the middle
        else
        {
            Node* pred = myFront;

            while (pred->next->priority <= priority)
                pred = pred->next;

            newptr->next = pred->next;
            pred->next = newptr;
        }

        mySize++;
    }
   // Get the first customer without removing
    QueueElement front() const
    {
        if (empty())
            return QueueElement();

        return myFront->data;
    }
   // Remove the first customer
    void dequeue()
    {
        if (empty())
            return;

        Node* temp = myFront;
        myFront = myFront->next;

        delete temp;
        // Queue became empty
        if (myFront == nullptr)
            myBack = nullptr;

        mySize--;
    }
    // Print the queue from front to back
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
    template <typename Action>
    void forEach(Action action) const
    {
        for (Node* current = myFront; current != nullptr; current = current->next)
            action(current->data);
    }

private:
    // Customer data, priority and next node
    struct Node
    {
        QueueElement data;
        int priority;
        Node* next;

        Node(const QueueElement& d, int p)
        {
            data = d;
            priority = p;
            next = nullptr;
        }
    };
// First node, last node and queue size
    Node* myFront;
    Node* myBack;
    int mySize;
};
