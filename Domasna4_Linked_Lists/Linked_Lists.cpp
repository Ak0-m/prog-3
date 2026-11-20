#include "Linked_Lists.hpp"
#include "iostream"

SLLNode::SLLNode(int val, SLLNode *next) : val(val), next(next)
{
}

int SLLNode::gval()
{
    return val;
}

SLLNode *SLLNode::gnext()
{
    return next;
}

void SLLNode::cnext(SLLNode *n)
{
    next = n;
}

SLL::SLL() : start(nullptr)
{
}

void SLL::print()
{
    SLLNode *p = start;

    while (p)
    {
        std::cout << p->gval() << " -> ";
        p = p->gnext();
    }
    std::cout << "NULL\n";
}

void SLL::addNode(int val, int idx)
{
    SLLNode *p = start;
    int i = 0;

    SLLNode *n = new SLLNode(val);

    if (!start)
    {
        start = n;
        return;
    }
    if (idx == -1)
    {
        n->cnext(start);
        start = n;
        return;
    }

    while (p->gnext() && i < idx)
    {
        p = p->gnext();
        ++i;
    }

    n->cnext(p->gnext());
    p->cnext(n);
}

bool SLL::removeByIdx(int idx)
{
    SLLNode *p = start;

    if (!p)
    {
        return false;
    }
    
    if (idx == 0)
    {
        start = p->gnext();
        delete p;
        return true;
    }
    
    int i = 0;

    while (p->gnext() && i < idx - 1)
    {
        p = p->gnext();
        ++i;
    }

    if (i == idx - 1 && p->gnext())
    {
        SLLNode *deleted = p->gnext();
        p->cnext(p->gnext()->gnext());
        delete deleted;        
        return true;
    }

    return false;
}

void SLL::removeByVal(int val, bool removeJustOne)
{
    SLLNode *n = start;
    SLLNode *pred = nullptr;

    while (n)
    {
        if (n->gval() == val)
        {
            if (n == start)
            {
                start = n->gnext();
                delete n;
                if (removeJustOne)
                {
                    return;
                }
                n = start;
                continue;
            }
            else
            {
                pred->cnext(n->gnext());
                delete n;
                if (removeJustOne)
                {
                    return;
                }
                n = pred;  
            }
        }
        pred = n;
        n = n->gnext();
    }    
}    

SLL::~SLL()
{
    SLLNode *p = start;
    SLLNode *next;

    while (p)
    {
        next = p->gnext();
        delete p;
        p = next;
    }
}
