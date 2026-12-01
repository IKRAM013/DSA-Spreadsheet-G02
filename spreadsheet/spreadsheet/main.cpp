#include <iostream>
#include "Cell.h"

using namespace std;

int main()
{
    Cell cell(Position(1, 2));

    cell.setData("150");
    cell.setValue(150);

    cout << "Position : " << cell.getPosition().toString() << endl;
    cout << "Raw Data : " << cell.getData() << endl;
    cout << "Value    : " << cell.getValue() << endl;

    return 0;
}