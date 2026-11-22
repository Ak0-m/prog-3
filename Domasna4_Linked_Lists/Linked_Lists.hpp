#pragma once
#include <climits>

class SLLNode
{
  private:
    int val;
    SLLNode *next;

  public:
    SLLNode(int val, SLLNode *next = nullptr);
    int gval();
    SLLNode *gnext();
    void cnext(SLLNode *n);
};

class SLL
{
  private:
    SLLNode *start;

  public:
    SLL();
    SLLNode *gStart();
    void sStart(SLLNode *p);
    void print();
    void addNode(int val, int idx = INT_MAX);
    bool removeByIdx(int idx);
    void removeByVal(int value, bool removeJustOne = true);
    ~SLL();
};

class CLL
{
  private:
    SLLNode *tail;

  public:
    CLL();
    SLLNode *gTail();
    void sTail(SLLNode *p);
    void print();
    void addNode(int val, int idx = INT_MAX);
    bool removeByIdx(int idx);
    void removeByVal(int value, bool removeJustOne = true);
    ~CLL();
};

class DLLNode
{
  private:
    int val;
    DLLNode *next;
    DLLNode *prev;

  public:
    DLLNode(int val, DLLNode *nx = nullptr, DLLNode *pr = nullptr);
    int gval();
    DLLNode *gnext();
    DLLNode *gprev();
    void cnext(DLLNode *n);
    void cprev(DLLNode *n);
};

class DLL
{
  private:
    DLLNode *start;

  public:
    DLL();
    DLLNode *gStart();
    void sStart(DLLNode *p);
    void print();
    void addNode(int val, int idx = INT_MAX);
    bool removeByIdx(int idx);
    void removeByVal(int value, bool removeJustOne = true);
    ~DLL();
};
