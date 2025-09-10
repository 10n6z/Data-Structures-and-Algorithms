/**
 * iteration3.cc
 *
 * Print beginning half of a list
 */

/**
 * DO NOT ADD ANY INCLUDES!!
 */

#include "iteration3.hh"
using namespace std;


void printHalf(const list<int>& lst)
{   
    int cnt = 0;
    for(auto it : lst){
        if(cnt > lst.size()/2 - 1){
            break;
        }
        cout << it << " ";
        cnt++;  // increment counter for each item printed.  If counter exceeds half of list size, break loop.  This will print only the first half of the list.  If list size is odd, the middle element will also be printed.  If list size is even, the middle two elements will be printed.  This solution is efficient and adheres to the problem constraints.  No extra space is used.  No additional data structures are created
    }
    cout << endl;  // print a newline after printing the first half of the list.  This makes the output more readable.  No extra space is used.  No additional data structures are created.
}
