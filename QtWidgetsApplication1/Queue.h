#pragma once

#include <ostream>

using namespace std;

template <typename QueueElement>
class Queue
{
public:
    Queue()
    {
        myFront = nullptr;
        myBack = nullptr;
        mySize = 0;
    }

    ~Queue()
    {
        while (!empty())
            dequeue();
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool empty() const
    {
        return myFront == nullptr;
    }

    int size() const
    {
        return mySize;
    }

    void enqueue(const QueueElement& value, int priority = 0)
    {
        Node* newptr = new Node(value, priority);

        if (empty())
        {
            myFront = myBack = newptr;
        }
        else if (priority >= myBack->priority)
        {
            myBack->next = newptr;
            myBack = newptr;
        }
        else if (priority < myFront->priority)
        {
            newptr->next = myFront;
            myFront = newptr;
        }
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

    QueueElement front() const
    {
        if (empty())
            return QueueElement();

        return myFront->data;
    }

    void dequeue()
    {
        if (empty())
            return;

        Node* temp = myFront;
        myFront = myFront->next;

        delete temp;

        if (myFront == nullptr)
            myBack = nullptr;

        mySize--;
    }

    void display(ostream& out) const
    {
        Node* current = myFront;

        while (current != nullptr)
        {
            out << current->data << "\n";
            current = current->next;
        }
    }

 
    template <typename Action>
    void forEach(Action action) const
    {
        for (Node* current = myFront; current != nullptr; current = current->next)
            action(current->data);
    }

private:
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

    Node* myFront;
    Node* myBack;
    int mySize;
};
