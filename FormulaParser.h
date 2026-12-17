
/*
Name: M.Obaid
Class: BSIT-III-A
Roll No.: 2502142
*/

#ifndef FORMULAPARSER_H
#define FORMULAPARSER_H

#include <string>
#include "Queue.h"
#include "Token.h"
#include "Tokenizer.h"
#include "InfixToPostfix.h"
#include "ExpressionTree.h"

using namespace std;

class FormulaParser
{
public:

    static bool compile(
        const string& formula,
        ExpressionTree& tree,
        string& error)
    {
        error = "";

        Queue<Token> infix;
        Queue<Token> postfix;

        // Step 1: Convert formula into tokens
        if (!Tokenizer::tokenize(
            formula, infix, error))
        {
            return false;
        }

        // Step 2: Convert infix into postfix
        if (!InfixToPostfix::convert(
            infix, postfix, error))
        {
            return false;
        }

        // Step 3: Build expression tree
        if (!tree.build(postfix, error))
        {
            return false;
        }

        return true;
    }
};

#endif
