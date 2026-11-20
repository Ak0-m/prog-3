#include "Linked_Lists.hpp"

int main()
{

    SLL sList;

    sList.removeByIdx(3);
    sList.addNode(3, -1);
    sList.addNode(3, -1);
    sList.addNode(3, 0);
    sList.addNode(3, 1);
    sList.print();
    sList.removeByVal(3, false);
    sList.print();
}
