
/*
Name: M.Obaid
Class: BSIT-III-A
Roll No.: 2502142
*/

#ifndef INFIXTOPOSTFIX_H
#define INFIXTOPOSTFIX_H

#include <string>
#include "Stack.h"
#include "Queue.h"
#include "Token.h"

using namespace std;

class InfixToPostfix
{
private:

    static int precedence(TokenType type)
    {
        if (type == MULTIPLY || type == DIVIDE)
            return 2;

        if (type == ADD || type == SUBTRACT)
            return 1;

        return 0;
    }

public:

    static bool convert(
        Queue<Token>& infix,
        Queue<Token>& postfix,
        string& error)
    {
        error = "";

        Stack<Token> operators;

        Token token;
        bool expectOperand = true;

        while (infix.dequeue(token))
        {
            // Numbers and cell references
            if (token.type == NUMBER || token.type == CELL)
            {
                if (!expectOperand)
                {
                    error = "Invalid expression";
                    return false;
                }

                postfix.enqueue(token);
                expectOperand = false;
            }

            // Opening parenthesis
            else if (token.type == LEFT_PAREN)
            {
                if (!expectOperand)
                {
                    error = "Invalid expression";
                    return false;
                }

                operators.push(token);
            }

            // Closing parenthesis
            else if (token.type == RIGHT_PAREN)
            {
                if (expectOperand)
                {
                    error = "Invalid expression";
                    return false;
                }

                bool foundOpening = false;

                while (operators.pop(token))
                {
                    if (token.type == LEFT_PAREN)
                    {
                        foundOpening = true;
                        break;
                    }

                    postfix.enqueue(token);
                }

                if (!foundOpening)
                {
                    error = "Mismatched parentheses";
                    return false;
                }

                expectOperand = false;
            }

            // Arithmetic operators
            else
            {
                if (expectOperand)
                {
                    error = "Invalid expression";
                    return false;
                }

                Token topToken;

                while (operators.top(topToken) &&
                    topToken.type != LEFT_PAREN &&
                    precedence(topToken.type) >=
                    precedence(token.type))
                {
                    operators.pop(topToken);
                    postfix.enqueue(topToken);
                }

                operators.push(token);
                expectOperand = true;
            }
        }

        if (expectOperand)
        {
            error = "Invalid expression";
            return false;
        }

        while (operators.pop(token))
        {
            if (token.type == LEFT_PAREN)
            {
                error = "Mismatched parentheses";
                return false;
            }

            postfix.enqueue(token);
        }

        return true;
    }
};

#endif
