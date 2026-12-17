
/*
Name: M.Obaid
Class: BSIT-III-A
Roll No.: 2502142
*/

#ifndef TOKEN_H
#define TOKEN_H

enum TokenType
{
    NUMBER,
    CELL,
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE,
    LEFT_PAREN,
    RIGHT_PAREN
};

struct Token
{
    TokenType type;
    double number;
    int cellId;
};

#endif
