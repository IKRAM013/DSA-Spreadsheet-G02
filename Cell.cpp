#include "Cell.h"
#include "ExpressionTree.h"

Cell::Cell(int id)
    : id(id), state(CellState::Text), value(0), tree(nullptr)
{
}

Cell::~Cell()
{
    delete tree;
}
