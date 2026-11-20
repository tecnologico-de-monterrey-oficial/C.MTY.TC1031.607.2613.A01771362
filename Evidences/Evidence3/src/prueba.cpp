#include <iostream>
#include "Heap.h"
using namespace std;

int main(){
    Heap<int> h ;
    cout << "Vacio? " << h.empty() << "\n"; 
    h.push(5);
    h.push(9);
    cout<< "size: " << h.size() << ", top: " << h.top() << "\n";
}