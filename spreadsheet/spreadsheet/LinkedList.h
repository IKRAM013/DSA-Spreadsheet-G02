
#pragma once

template <typename T>
class LinkedList
{
public:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& value)
        {
            data = value;
            next = nullptr;
        }
    };

private:
    Node* headNode_;
    Node* tailNode_;
    int count_;

public:

    // Constructor
    LinkedList()
    {
        headNode_ = nullptr;
        tailNode_ = nullptr;
        count_ = 0;
    }

    // Destructor
    ~LinkedList()
    {
        clear();
    }

    // Copy constructor
    LinkedList(const LinkedList& other)
    {
        headNode_ = nullptr;
        tailNode_ = nullptr;
        count_ = 0;

        Node* current = other.headNode_;

        while (current != nullptr)
        {
            pushBack(current->data);
            current = current->next;
        }
    }

    // Assignment operator
    LinkedList& operator=(const LinkedList& other)
    {
        if (this != &other)
        {
            clear();

            Node* current = other.headNode_;

            while (current != nullptr)
            {
                pushBack(current->data);
                current = current->next;
            }
        }

        return *this;
    }

    // Insert element at the end
    void pushBack(const T& value)
    {
        Node* newNode = new Node(value);

        if (headNode_ == nullptr)
        {
            headNode_ = newNode;
            tailNode_ = newNode;
        }
        else
        {
            tailNode_->next = newNode;
            tailNode_ = newNode;
        }

        count_++;
    }

    // Remove an element
    bool remove(const T& value)
    {
        Node* current = headNode_;
        Node* previous = nullptr;

        while (current != nullptr)
        {
            if (current->data == value)
            {
                if (previous == nullptr)
                {
                    headNode_ = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                if (current == tailNode_)
                {
                    tailNode_ = previous;
                }

                delete current;
                count_--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Search for an element
    bool contains(const T& value) const
    {
        Node* current = headNode_;

        while (current != nullptr)
        {
            if (current->data == value)
            {
                return true;
            }

            current = current->next;
        }

        return false;
    }

    // Return number of elements
    int size() const
    {
        return count_;
    }

    // Check whether list is empty
    bool empty() const
    {
        return count_ == 0;
    }

    // Delete all elements
    void clear()
    {
        Node* current = headNode_;

        while (current != nullptr)
        {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        headNode_ = nullptr;
        tailNode_ = nullptr;
        count_ = 0;
    }

    // Return first node
    Node* head() const
    {
        return headNode_;
    }
};
#pragma once
