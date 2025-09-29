#include "AVL.h"
#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;

bool checkName(const string& name)
{
    if (name.empty()) return false;
    for (char c : name) {
        if (!isalpha(c) && !isspace(c)) return false;
    }
    return true;
}

bool checkID(const string& id_string)
{
    if (id_string.length() != 8) return false;
    for (char c : id_string)
    {
        if (!isdigit(c)) return false;
    }
    return true;
}

int main()
{
    AVLtree tree;
    string input;
    int numCommands;
    cin >> numCommands;
    getline(cin, input); //collect \n after cin
    for(int i = 0; i < numCommands; i++)
    {
        getline(cin, input);
        stringstream istream(input);
        string command;
        istream >> command; //extract command from input
        if(command == "insert")
        {
            string name_q; //quoted name
            string id_string;
            
            istream >> name_q;
            while (name_q.front() == '"' && name_q.back() != '"' && !istream.eof()) //eof incase spaces
            {
                string next_part;
                istream >> next_part;
                name_q += " " + next_part;
            }
            istream >> id_string;
            //check if theres anything left in istream (check how much chars in buffer are available)
            if (istream.rdbuf()->in_avail() == 0 && name_q.length() > 1 && name_q.front() == '"' && name_q.back() == '"') //front and back return a char
            {
                string name = name_q.substr(1, name_q.length() - 2);
                if (checkName(name) && checkID(id_string))
                {
                    tree.insert(name, stoi(id_string));
                }
                else { cout << "unsuccessful" << endl; }
            }
            else { cout << "unsuccessful" << endl; }
        }
        else if(command == "remove")
        {
            string id_string;
            istream >> id_string;

            if(checkID(id_string) && istream.rdbuf()->in_avail() == 0)
            {
                tree.remove(stoi(id_string));
            }
            else { cout << "unsuccessful" << endl; }
        }
        else if(command == "search")
        {
            string val;
            istream >> val;
            
            if (val.front() == '"') //check if front has quotes (name search)
            {
                while (val.back() != '"' && !istream.eof())
                {
                    string next_part;
                    istream >> next_part;
                    val += " " + next_part;
                }
                
                if (val.back() == '"' && istream.rdbuf()->in_avail() == 0)
                {
                    string name = val.substr(1, val.length() - 2);
                    if (checkName(name))
                    {
                        tree.searchName(name);
                    }
                    else { cout << "unsuccessful" << endl; }
                }
                else { cout << "unsuccessful" << endl; }
            }
            else
            {
                if (checkID(val) && istream.rdbuf()->in_avail() == 0)
                {
                    tree.searchID(stoi(val));
                }
                else { cout << "unsuccessful" << endl; }
            }
        }
        else if(command == "printInorder") {
            if (istream.rdbuf()->in_avail() == 0) tree.printInorder();
            else { cout << "unsuccessful" << endl; }
        }
        else if (command == "printPreorder") {
            if (istream.rdbuf()->in_avail() == 0) tree.printPreorder();
            else { cout << "unsuccessful" << endl; }
        }
        else if (command == "printPostorder") {
            if (istream.rdbuf()->in_avail() == 0) tree.printPostorder();
            else { cout << "unsuccessful" << endl; }
        }
        else if (command == "printLevelCount") {
            if (istream.rdbuf()->in_avail() == 0) tree.printLevelCount();
            else { cout << "unsuccessful" << endl; }
        }
        else if (command == "removeInorder")
        {
            string n_string;
            istream >> n_string;
            
            bool is_num = !n_string.empty();
            for(char c : n_string)
            {
                if(!isdigit(c))
                {
                    is_num = false;
                    break;
                }
            }
            
            if (is_num && istream.rdbuf()->in_avail() == 0)
            {
                tree.removeInorder(stoi(n_string));
            }
            else { cout << "unsuccessful" << endl; }
        }
        else { cout << "unsuccessful" << endl; }
    }
    return 0;
}