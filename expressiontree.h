
/*
Name: M.Obaid
Class: BSIT-III-A
Roll No.: 2502142

*/

#ifndef EXPRESSIONTREE_H
#define EXPRESSIONTREE_H

#include <string>
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "Token.h"
#include "IValueSource.h"

using namespace std;

class ExpressionTree
{
private:

    struct ExprNode
    {
        TokenType type;
        double number;
        int cellId;

        ExprNode* left;
        ExprNode* right;
    };

    ExprNode* root_;

    void deleteTree(ExprNode* node)
    {
        if (node == nullptr)
            return;

        deleteTree(node->left);
        deleteTree(node->right);

        delete node;
    }

    bool calculate(
        ExprNode* node,
        const IValueSource& src,
        double& result,
        string& error) const
    {
        if (node == nullptr)
            return false;

        if (node->type == NUMBER)
        {
            result = node->number;
            return true;
        }

        if (node->type == CELL)
        {
            return src.getValue(
                node->cellId, result, error);
        }

        double leftValue;
        double rightValue;

        if (!calculate(node->left, src, leftValue, error))
            return false;

        if (!calculate(node->right, src, rightValue, error))
            return false;

        switch (node->type)
        {
            case ADD:
                result = leftValue + rightValue;
                break;

            case SUBTRACT:
                result = leftValue - rightValue;
                break;

            case MULTIPLY:
                result = leftValue * rightValue;
                break;

            case DIVIDE:

                if (rightValue == 0)
                {
                    error = "Division by zero";
                    return false;
                }

                result = leftValue / rightValue;
                break;

            default:
                error = "Invalid operator";
                return false;
        }

        return true;
    }

    void collect(
        ExprNode* node,
        LinkedList<int>& out) const
    {
        if (node == nullptr)
            return;

        if (node->type == CELL)
        {
            if (!out.contains(node->cellId))
                out.pushBack(node->cellId);
        }

        collect(node->left, out);
        collect(node->right, out);
    }

public:

    ExpressionTree()
    {
        root_ = nullptr;
    }

    ~ExpressionTree()
    {
        deleteTree(root_);
    }

    ExpressionTree(const ExpressionTree&) = delete;

    ExpressionTree& operator=(const ExpressionTree&) = delete;

    bool build(Queue<Token>& postfix, string& error)
    {
        deleteTree(root_);
        root_ = nullptr;

        error = "";

        Stack<ExprNode*> s;

        Token token;

        while (postfix.dequeue(token))
        {
            ExprNode* node = new ExprNode;

            node->type = token.type;
            node->number = token.number;
            node->cellId = token.cellId;

            node->left = nullptr;
            node->right = nullptr;

            if (token.type == NUMBER || token.type == CELL)
            {
                s.push(node);
            }
            else
            {
                ExprNode* right;
                ExprNode* left;

                if (!s.pop(right))
                {
                    delete node;
                    error = "Invalid expression";
                    break;
                }

                if (!s.pop(left))
                {
                    deleteTree(right);
                    delete node;
                    error = "Invalid expression";
                    break;
                }

                node->left = left;
                node->right = right;

                s.push(node);
            }
        }

        if (error != "")
        {
            ExprNode* temp;

            while (s.pop(temp))
                deleteTree(temp);

            return false;
        }

        if (s.size() != 1)
        {
            error = "Invalid expression";

            ExprNode* temp;

            while (s.pop(temp))
                deleteTree(temp);

            return false;
        }

        s.pop(root_);

        return true;
    }

    bool evaluate(
        const IValueSource& src,
        double& result,
        string& error) const
    {
        error = "";

        if (root_ == nullptr)
        {
            error = "Empty expression";
            return false;
        }

        return calculate(root_, src, result, error);
    }

    void collectCellIds(LinkedList<int>& out) const
    {
        collect(root_, out);
    }
};

#endif
