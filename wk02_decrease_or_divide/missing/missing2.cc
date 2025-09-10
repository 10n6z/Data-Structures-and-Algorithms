#include <cstdlib>
#include <iostream>
#include "test.hh"

int searchSmallestMissing(int* A, int left, int right){
    //TODO: your code here
    if (left == right) {
        if(A[left] == A[left - 1] + 1) return NO_VALUE_MISSING;
        return A[left - 1] + 1;
    }

    int mid = (left + right) / 2;
    if (A[mid] - A[0] > mid) return searchSmallestMissing(A, left, mid);
    else return searchSmallestMissing(A, mid + 1, right);
    //return missing value OR
    //return NO_VALUE_MISSING if no value is missing
}
