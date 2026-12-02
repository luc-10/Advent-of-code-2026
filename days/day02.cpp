#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

using namespace std;

int getPos(char c, string s){
    int n=s.size();
    for (int i=0;i<n;i++){
        if (c==s[i]) return i;
    }
    return -1;
}

vector<int> getOccurrences(string & line, string s){
    vector<int> occurrences(s.size());
    for(char c: line){
        occurrences[getPos(c, s)]++;
    }
    return occurrences;
}

void day2Part1(){
    string line = readLine("day02.txt");
    int pos=0, index=0;
    for (char c: line){
        int nextIndex=getPos(c, "roygbv");
        if (nextIndex>index){
            pos+=nextIndex-index;
        } else {
            pos+=nextIndex-index+6;
        }
        index=nextIndex;
    }
    cout << pos << '\n';
}

void day2Part2(){
    string line=readLine("day02.txt");
    string s="rvbgyo";
    int n=s.size();
    auto occurrences=getOccurrences(line, s);
    int dist=0, prevPos=0;
    for (int i=0;i<n;i++){
        if (occurrences[i]>0){
            dist+=6*occurrences[i]-(i-prevPos);
            prevPos=i;
        }

    }
    cout << dist << '\n';
}

void day2(){
    day2Part1();
    day2Part2();
}