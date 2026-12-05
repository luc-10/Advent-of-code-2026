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

inline string readLine(string path){
    path="inputFiles/"+path;
    ifstream in(path);
    string line;
    getline(in, line);
    return line;
}

inline vector<string> readLines(string path){
    path="inputFiles/"+path;
    ifstream in(path);
    vector<string> lines(0);
    string s;
    while (getline(in, s)) lines.push_back(s);
    return lines;
}

inline vector<string> readWords(string path){
    path="inputFiles/"+path;
    ifstream in(path);
    vector<string> words(0);
    string s;
    while(getline(in, s, ' ')) words.push_back(s);
    return words;
}