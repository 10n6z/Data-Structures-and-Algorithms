#include <cstdlib>
#include <iostream>
#include "test.hh"

int searchSmallestMissingIteration(int* arr, int size){
    //TODO: your code here
    for(int i = 1; i < size; i++){
        if(arr[i] == arr[i-1] + 1) continue;
        else return arr[i-1] + 1;
    }
    //return missing value OR
    //return NO_VALUE_MISSING if no value is missing
    return NO_VALUE_MISSING;
}
