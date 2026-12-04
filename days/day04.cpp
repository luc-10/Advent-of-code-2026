#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

using namespace std;

bool check(string& line, int len){
    vector<int> cols(len);
    int n=line.size();
    for (int i=0;i<n;i++){
        if (line[i]!='?'){
            if (cols[i%len]==0 || cols[i%len]==line[i]){
                cols[i%len]=line[i];
            } else {
                return false;
            }
        }
    }

    return true;
}

void day4Part1(){
    auto lines=readLines("day04.txt");
    int sum=0;
    for (string& line: lines){
        int len=1;
        while (!check(line, len)){
            len++;
        }
        sum+=len;
    }
    cout << sum << '\n';
}

void day4Part2(){
    
    auto lines=readLines("day04.txt");
    string text;
    for (string &s: lines){
        text+=s;
    }
    int len=1;
    while (!check(text, len)){
            len++;
    }
    cout << len << '\n';
}

void day4(){
    day4Part1();
    day4Part2();
}