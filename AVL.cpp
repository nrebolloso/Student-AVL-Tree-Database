#include "AVL.h"
#include <iostream>
#include <algorithm>
#include <stack>
#include <vector>
using namespace std;

AVLtree::AVLtree() : root(nullptr) {}

AVLtree::~AVLtree()
{
    destroyTree(root);
}

void AVLtree::destroyTree(Node* node) //post order deletion
{
    if (node)
    {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

void AVLtree::insert(string& name, int id)
{
    bool success = true;
    root = insertRecursive(root, name, id, success);
    cout << (success ? "successful" : "unsuccessful") << endl;
}

Node* AVLtree::rotateRight(Node* oldRoot)
{
    Node* newRoot = oldRoot->left;
    Node* nRootRight = newRoot->right;
    newRoot->right = oldRoot;
    oldRoot->left = nRootRight;
    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

Node* AVLtree::rotateLeft(Node* oldRoot)
{
    Node* newRoot = oldRoot->right;
    Node* nRootLeft = newRoot->left;
    newRoot->left = oldRoot;
    oldRoot->right = nRootLeft;
    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

Node* AVLtree::insertRecursive(Node* node, string& name, int id, bool& success)
{
    if(!node)
    {
        return new Node(name, id);
    }
    if(id < node->id)
    {
        node->left = insertRecursive(node->left, name, id, success);
    }
    else if(id > node->id)
    {
        node->right = insertRecursive(node->right, name, id, success);
    }
    else
    {
        success = false;
        return node;
    }

    updateHeight(node);
    int balFactor = getBalFactor(node);

    if(balFactor < -1 && id > node->right->id) return rotateLeft(node); //RR
    if(balFactor > 1 && id < node->left->id) return rotateRight(node); //LL
    if(balFactor < -1 && id < node->right->id) //RL
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    if(balFactor > 1 && id > node->left->id) //LR
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    return node;
}

void AVLtree::remove(int id)
{
    bool successful = false;
    root = removeRecursive(id, root, successful);
    
    cout << (successful ? "successful" : "unsuccessful") << endl;
}

Node* AVLtree::removeRecursive(int id, Node* node, bool& successful)
{
    if(node == nullptr) return nullptr;

    if(id > node->id)
    {
        node->right = removeRecursive(id, node->right, successful);
    }
    else if(id < node->id)
    {
        node->left = removeRecursive(id, node->left, successful);
    }
    else
    {
        successful = true;
        if(!(node->left && node->right))
        {
            Node* child = node->right ? node->right : node->left;
            if(child) //one child case
            {
                delete node;
                return child;
            }
            else { delete node; return nullptr;} //no child case
        }
        else //2 child case
        {
            Node* inorderSucessor = getInorderSuccessor(node->right);
            node->id = inorderSucessor->id;
            node->name = inorderSucessor->name;
            node->right = removeRecursive(inorderSucessor->id, node->right, successful);
        }
    }
    return node;
}

void AVLtree::removeInorder(int n) {
    bool successful = false;
    root = removeInorderRecursive(root, n, successful);
    if (successful) { cout << "successful" << endl; }
    else { cout << "unsuccessful" << endl; }
}

Node* AVLtree::removeInorderRecursive(Node* node, int& n, bool& successful)
{
    if (node == nullptr)
    {
        return nullptr;
    }

    node->left = removeInorderRecursive(node->left, n, successful);
    if (successful)
    {
        return node;
    }
    if (n == 0)
    {
        bool temp = false; 
        Node* resultNode = removeRecursive(node->id, node, temp);
        successful = true;
        return resultNode;
    }
    n--;
    node->right = removeInorderRecursive(node->right, n, successful);
    return node;
}

Node* AVLtree::getInorderSuccessor(Node* node) //node should be right child
{
    while(node && node->left)
    {
        node = node->left;
    }
    return node;
}

void AVLtree::updateHeight(Node* node) {node->height = 1 + max(getHeight(node->left), getHeight(node->right));} //add 1 to largeset subtree for new node height

void AVLtree::searchID(int id)
{
    Node* curr = root;
    while(curr)
    {
        if(curr->id == id) { cout << curr->name << endl; return; }
        if(id > curr->id) { curr = curr->right; }
        else { curr = curr->left; }
    }
    cout << "unsuccessful" << endl;
    return;
}

void AVLtree::searchName(string name)
{
    if(!root) { cout << "unsuccessful" << endl; return; }
    vector<int> foundMatches;

    stack<Node*> stack;
    stack.push(root);
    while(!stack.empty())
    {
        Node* curr = stack.top();
        stack.pop();
        if(curr->name == name)
        {
            foundMatches.push_back(curr->id);
        }
        if(curr->right) stack.push(curr->right);
        if(curr->left) stack.push(curr->left);
    }
    if(foundMatches.empty()) { cout << "unsuccessful" << endl; return; }
    for(int id : foundMatches)
    {
        cout << id << endl;
    }
}

int AVLtree::getHeight(Node* node)
{
    return node ? node->height : 0;
}

int AVLtree::getBalFactor(Node* node)
{
    return node ? getHeight(node->left) - getHeight(node->right) : 0; //getHeight instead of ->height incase nullptr
}

void AVLtree::printPreorder() {
    bool isFirst = true;
    printPreorderRecursive(root, isFirst);
    cout << endl;
}

void AVLtree::printPreorderRecursive(Node* node, bool& isFirst) {
    if (node == nullptr) {
        return;
    }

    if (!isFirst) {
        cout << ", ";
    }
    cout << node->name;
    isFirst = false;

    printPreorderRecursive(node->left, isFirst);
    printPreorderRecursive(node->right, isFirst);
}

void AVLtree::printInorder()
{
    bool isFirst = true;
    printInorderRecursive(root, isFirst);
    cout << endl;
}

void AVLtree::printInorderRecursive(Node* node, bool& isFirst)
{
    if (node == nullptr) {
        return;
    }
    printInorderRecursive(node->left, isFirst);
    if (!isFirst) {
        cout << ", ";
    }
    cout << node->name;
    isFirst = false;

    printInorderRecursive(node->right, isFirst);
}

void AVLtree::printPostorder()
{
    bool isFirst = true;
    printPostorderRecursive(root, isFirst);
    cout << endl;
}

void AVLtree::printPostorderRecursive(Node* node, bool& isFirst)
{
    if (node == nullptr) {
        return;
    }
    printPostorderRecursive(node->left, isFirst);
    printPostorderRecursive(node->right, isFirst);
    if (!isFirst) {
        cout << ", ";
    }
    cout << node->name;
    isFirst = false;
}

void AVLtree::printLevelCount()
{
    cout << getHeight(root) << endl;

}