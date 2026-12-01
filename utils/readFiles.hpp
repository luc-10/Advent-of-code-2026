#include <bits/stdc++.h>

using namespace std;

inline vector<int> readInts(string path){
    path="inputFiles/"+path;
    ifstream in(path);
    vector<int> nums(0);
    int x;
    while(in >> x) nums.push_back(x);
    return nums;
}