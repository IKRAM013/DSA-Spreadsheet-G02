
/*
Name: M.Obaid
Class: BSIT-III-A
Roll No.: 2502142
*/

#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>
#include <cctype>
#include <cstdlib>
#include "Queue.h"
#include "Token.h"

using namespace std;

class Tokenizer
{
public:

    static bool tokenize(
        const string& formula,
        Queue<Token>& output,
        string& error)
    {
        error = "";

        int i = 0;
        int length = (int)formula.length();

        if (length > 0 && formula[0] == '=')
            i++;

        while (i < length)
        {
            if (isspace((unsigned char)formula[i]))
            {
                i++;
                continue;
            }

            Token token;

            token.number = 0;
            token.cellId = -1;

            // Number
            if (isdigit((unsigned char)formula[i]) ||
                formula[i] == '.')
            {
                string value;
                bool decimal = false;

                while (i < length &&
                    (isdigit((unsigned char)formula[i]) ||
                     formula[i] == '.'))
                {
                    if (formula[i] == '.')
                    {
                        if (decimal)
                        {
                            error = "Invalid number";
                            return false;
                        }

                        decimal = true;
                    }

                    value += formula[i];
                    i++;
                }

                if (value == ".")
                {
                    error = "Invalid number";
                    return false;
                }

                token.type = NUMBER;
                token.number = atof(value.c_str());

                output.enqueue(token);
            }

            // Cell reference (A1 to Z99)
            else if (isalpha((unsigned char)formula[i]))
            {
                char column = (char)toupper(
                    (unsigned char)formula[i]);

                if (column < 'A' || column > 'Z')
                {
                    error = "Invalid cell reference";
                    return false;
                }

                i++;

                if (i >= length ||
                    !isdigit((unsigned char)formula[i]))
                {
                    error = "Invalid cell reference";
                    return false;
                }

                int row = 0;

                while (i < length &&
                    isdigit((unsigned char)formula[i]))
                {
                    row = row * 10 + (formula[i] - '0');
                    i++;
                }

                if (row < 1 || row > 99)
                {
                    error = "Cell reference out of range";
                    return false;
                }

                token.type = CELL;

                token.cellId =
                    (row - 1) * 26 + (column - 'A');

                output.enqueue(token);
            }

            // Addition
            else if (formula[i] == '+')
            {
                token.type = ADD;
                output.enqueue(token);
                i++;
            }

            // Subtraction
            else if (formula[i] == '-')
            {
                token.type = SUBTRACT;
                output.enqueue(token);
                i++;
            }

            // Multiplication
            else if (formula[i] == '*')
            {
                token.type = MULTIPLY;
                output.enqueue(token);
                i++;
            }

            // Division
            else if (formula[i] == '/')
            {
                token.type = DIVIDE;
                output.enqueue(token);
                i++;
            }

            // Opening bracket
            else if (formula[i] == '(')
            {
                token.type = LEFT_PAREN;
                output.enqueue(token);
                i++;
            }

            // Closing bracket
            else if (formula[i] == ')')
            {
                token.type = RIGHT_PAREN;
                output.enqueue(token);
                i++;
            }

            else
            {
                error = "Invalid character in formula";
                return false;
            }
        }

        return true;
    }
};

#endif
