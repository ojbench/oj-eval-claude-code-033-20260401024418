#include "list.hpp"
#include <iostream>
#include <string>

using namespace std;
using namespace sjtu;

int main() {
    // Simple test to ensure compilation works
    list<int> mylist;

    string command;
    while (cin >> command) {
        if (command == "push_back") {
            int val;
            cin >> val;
            mylist.push_back(val);
        } else if (command == "push_front") {
            int val;
            cin >> val;
            mylist.push_front(val);
        } else if (command == "pop_back") {
            mylist.pop_back();
        } else if (command == "pop_front") {
            mylist.pop_front();
        } else if (command == "size") {
            cout << mylist.size() << endl;
        } else if (command == "empty") {
            cout << (mylist.empty() ? "true" : "false") << endl;
        } else if (command == "front") {
            cout << mylist.front() << endl;
        } else if (command == "back") {
            cout << mylist.back() << endl;
        } else if (command == "print") {
            for (auto it = mylist.begin(); it != mylist.end(); ++it) {
                cout << *it << " ";
            }
            cout << endl;
        } else if (command == "clear") {
            mylist.clear();
        }
    }

    return 0;
}
