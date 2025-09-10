/**
 * iteration2.cc
 *
 * Print every second item of a list starting from the first item
 */

/**
 * DO NOT ADD ANY INCLUDES!!
 */

#include "iteration2.hh"
using namespace std;


void printEverySecond(const list<int>& lst)
{   
    int cnt = 0;
    for(auto it : lst){
        if(cnt % 2 == 0){
            cout << it << " ";
        }
        cnt++;
    }
    cout << endl;
}
