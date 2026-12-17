#pragma once

template <typename T>
class LinkedList
{
public:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& value) : data(value), next(nullptr) {}
    };

private:
    Node* headNode_;
    Node* tailNode_;
    int count_;

public:
    LinkedList() : headNode_(nullptr), tailNode_(nullptr), count_(0) {}

    ~LinkedList() { clear(); }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Add at the end, O(1)
    void pushBack(const T& v)
    {
        Node* node = new Node(v);

        if (headNode_ == nullptr)
            headNode_ = node;
        else
            tailNode_->next = node;

        tailNode_ = node;
        count_++;
    }

    // Remove the first match, O(n)
    bool remove(const T& v)
    {
        Node* previous = nullptr;
        Node* current = headNode_;

        while (current != nullptr)
        {
            if (current->data == v)
            {
                if (previous == nullptr)
                    headNode_ = current->next;
                else
                    previous->next = current->next;

                if (current == tailNode_)
                    tailNode_ = previous;

                delete current;
                count_--;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    bool contains(const T& v) const
    {
        for (Node* current = headNode_; current != nullptr; current = current->next)
        {
            if (current->data == v)
                return true;
        }

        return false;
    }

    int size() const { return count_; }

    bool empty() const { return count_ == 0; }

    void clear()
    {
        while (headNode_ != nullptr)
        {
            Node* temp = headNode_;
            headNode_ = headNode_->next;
            delete temp;
        }

        tailNode_ = nullptr;
        count_ = 0;
    }

    Node* head() const { return headNode_; }
};
