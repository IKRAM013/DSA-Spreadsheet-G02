
/*
Name: M.Obaid
Class: BSIT-III-A
Roll No.: 2502142
*/

#ifndef STACK_H
#define STACK_H

template <class T>
class Stack
{
private:

    struct Node
    {
        T data;
        Node* next;
    };

    Node* topNode_;
    int count_;

public:

    Stack()
    {
        topNode_ = nullptr;
        count_ = 0;
    }

    ~Stack()
    {
        clear();
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& value)
    {
        Node* newNode = new Node;

        newNode->data = value;
        newNode->next = topNode_;

        topNode_ = newNode;
        count_++;
    }

    bool pop(T& out)
    {
        if (empty())
            return false;

        Node* temp = topNode_;

        out = temp->data;

        topNode_ = topNode_->next;

        delete temp;

        count_--;

        return true;
    }

    bool top(T& out)
    {
        if (empty())
            return false;

        out = topNode_->data;

        return true;
    }

    bool empty()
    {
        return topNode_ == nullptr;
    }

    int size()
    {
        return count_;
    }

    void clear()
    {
        while (topNode_ != nullptr)
        {
            Node* temp = topNode_;

            topNode_ = topNode_->next;

            delete temp;
        }

        count_ = 0;
    }
};

#endif
