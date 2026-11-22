#include "Linked_Lists.hpp"
#include <numeric>
#include <iostream>
#include <vector>

int main()
{
    std::cout << "kolku elementi da imaat nizite i za kolku da se rotiraat: ";
    int n, r;

    std::cin >> n >> r;
    r = r % n;
    
    std::vector<int> v(n);
    SLL sll;
    CLL cll;
    DLL dll;

    for (int i = 0; i < n; ++i)
    {
        v[i] = i;
        sll.addNode(i);
        cll.addNode(i);
        dll.addNode(i);
    }

    std::cout << "vektor: ";
    for (auto i : v)
    {
        std::cout << i << " ";
    }
    std::cout << "\n";

    std::cout << "SLL: ";
    sll.print();
    std::cout << "CLL: ";
    cll.print();
    std::cout << "DLL: ";
    dll.print();

    std::cout << "Posle Rotacija: \n";

    {
        int r2 = (n - r % n) % n;
        int cycles = std::gcd(n, r2);
        for (int i = 0; i < cycles; ++i)
        {
            int start = v[i];
            int curr = i;
            while (true)
            {
                int next = (curr + r2) % n;
                if (next == i)
                {
                    break;
                }
                v[curr] = v[next];
                curr = next;
            }
            v[curr] = start; 
        }
    }
    std::cout << "vektor: ";
    for (auto i : v)
    {
        std::cout << i << " ";
    }
    std::cout << "\n";

    {
        SLLNode *tail = sll.gStart();
        while (tail->gnext())
        {
            tail = tail->gnext();
        }
        tail->cnext(sll.gStart());
        SLLNode *p = sll.gStart();
        int idx = 0;
        while (n - r - idx > 1)
        {
            p = p->gnext();
            ++idx;
        }
        sll.sStart(p->gnext());
        p->cnext(nullptr);
    }
    std::cout << "SLL: ";
    sll.print();

    {
        SLLNode *p = cll.gTail()->gnext();
        int idx = 0;
        while (n - r - idx > 1)
        {
            p = p->gnext();
            ++idx;
        }
        cll.sTail(p);
    }
    std::cout << "CLL: ";
    cll.print();

    {
        DLLNode *tail = dll.gStart();
        while (tail->gnext())
        {
            tail = tail->gnext();
        }
        tail->cnext(dll.gStart());
        dll.gStart()->cprev(tail);
        DLLNode *p = dll.gStart();
        int idx = 0;
        while (n - r - idx > 0)
        {
            p = p->gnext();
            ++idx;
        }
        dll.sStart(p);
        dll.gStart()->gprev()->cnext(nullptr);
        dll.gStart()->cprev(nullptr);
    }
    std::cout << "DLL: ";
    dll.print();

    return 0;
}
