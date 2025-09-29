#pragma once
#include <string>
using namespace std;

struct Node
{
public:
    string name;
    int id;
    Node* left;
    Node* right;
    int height;
    Node(string name, int id) : name(name), id(id), left(nullptr), right(nullptr), height(1) {}

};

class AVLtree
{
friend class TestAVLtree;
private:
    Node* root;

    Node* rotateRight(Node* node);
    Node* rotateLeft(Node* node);
    Node* insertRecursive(Node* node, string& name, int id, bool& success);
    Node* getInorderSuccessor(Node* node);
    Node* removeRecursive(int id, Node* node, bool& deleted);
    Node* removeInorderRecursive(Node* node, int& n, bool& successful);
    void destroyTree(Node* node);
    int getHeight(Node* node);
    int getBalFactor(Node* node);
    void printPreorderRecursive(Node* node, bool& isFirst);
    void printInorderRecursive(Node* node, bool& isFirst);
    void printPostorderRecursive(Node* node, bool& isFirst);
    void updateHeight(Node* node);

public:
    AVLtree();
    ~AVLtree();
    
    void insert(string& name, int id);
    void remove(int id);
    void removeInorder(int n);
    void searchID(int id);
    void searchName(string name);
    void printPreorder();
    void printInorder();
    void printPostorder();
    void printLevelCount();
};