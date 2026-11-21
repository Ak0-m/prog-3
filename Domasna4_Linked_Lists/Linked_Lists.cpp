#include "Linked_Lists.hpp"
#include "iostream"

SLLNode::SLLNode(int val, SLLNode *next) : val(val), next(next)
{
}

int SLLNode::gval()
{
    return this->val;
}

SLLNode *SLLNode::gnext()
{
    return this->next;
}

void SLLNode::cnext(SLLNode *n)
{
    this->next = n;
}

SLL::SLL() : start(nullptr)
{
}

void SLL::print()
{
    SLLNode *p = this->start;

    while (p)
    {
        std::cout << p->gval() << " -> ";
        p = p->gnext();
    }
    std::cout << "NULL\n";
}

void SLL::addNode(int val, int idx)
{
    SLLNode *p = this->start;
    int i = 0;

    SLLNode *n = new SLLNode(val);

    if (!start)
    {
        this->start = n;
        return;
    }
    if (idx == -1)
    {
        n->cnext(start);
        this->start = n;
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
    SLLNode *p = this->start;

    if (!p)
    {
        return false;
    }

    if (idx == 0)
    {
        this->start = p->gnext();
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
    SLLNode *n = this->start;
    SLLNode *pred = nullptr;

    while (n)
    {
        if (n->gval() == val)
        {
            if (n == this->start)
            {
                this->start = n->gnext();
                delete n;
                if (removeJustOne)
                {
                    return;
                }
                n = this->start;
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
    SLLNode *p = this->start;
    SLLNode *next;

    while (p)
    {
        next = p->gnext();
        delete p;
        p = next;
    }
}

CLL::CLL() : tail(nullptr)
{
}

void CLL::print()
{
    SLLNode *p = this->tail;

    if (!p)
    {
        return;
    }

    p = p->gnext();

    while (p != tail)
    {
        std::cout << p->gval() << " -> ";
        p = p->gnext();
    }
    std::cout << p->gval() << "(TAIL)\n";
}

void CLL::addNode(int val, int idx)
{
    SLLNode *p = this->tail;
    int i = 0;

    SLLNode *n = new SLLNode(val);

    if (!tail)
    {
        n->cnext(n);
        this->tail = n;
        return;
    }
    if (idx == -1)
    {
        n->cnext(tail->gnext());
        tail->cnext(n);
        return;
    }

    p = p->gnext();

    while (p != this->tail && i < idx)
    {
        p = p->gnext();
        ++i;
    }

    n->cnext(p->gnext());
    p->cnext(n);
    if (p == this->tail)
    {
        this->tail = n;
    }
}

bool CLL::removeByIdx(int idx)
{
    SLLNode *p = this->tail;

    if (!p)
    {
        return false;
    }

    p = p->gnext();

    if (idx == 0)
    {
        if (p == this->tail)
        {
            tail = nullptr;
        }
        else
        {
            this->tail->cnext(p->gnext());
        }
        delete p;
        return true;
    }

    int i = 0;

    while (p->gnext() != this->tail && i < idx - 1)
    {
        p = p->gnext();
        ++i;
    }

    if (i == idx - 1 && this->tail != p)
    {
        SLLNode *deleted = p->gnext();
        p->cnext(p->gnext()->gnext());
        if (deleted == this->tail)
        {
            this->tail = p;
        }
        delete deleted;
        return true;
    }

    return false;
}

void CLL::removeByVal(int val, bool removeJustOne)
{
    if (!this->tail)
    {
        return;
    }
    SLLNode *n = this->tail->gnext();
    SLLNode *pred = this->tail;

    while (n != this->tail)
    {
        if (n->gval() == val)
        {
            pred->cnext(n->gnext());
            delete n;
            if (removeJustOne)
            {
                return;
            }
            n = pred;
        }
        pred = n;
        n = n->gnext();
    }
    if (n->gval() == val)
    {
        if (pred == n)
        {
            this->tail = nullptr;
        }
        else
        {
            pred->cnext(n->gnext());
            this->tail = pred;
        }
        delete n;
    }    
}

CLL::~CLL()
{
    if (!tail)
    {
        return;
    }

    SLLNode *p = this->tail->gnext();
    SLLNode *next = this->tail->gnext()->gnext();

    while (next != this->tail)
    {
        next = p->gnext();
        delete p;
        p = next;
    }

    delete next;
    this->tail = nullptr;
}
