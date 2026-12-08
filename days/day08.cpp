#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

typedef long long ll;

void day8Part1(){
    auto lines=readLines("day08.txt");
    string password;
    int start, length;
    stringstream ss(lines[0]);
    ss >> password >> password;
    sscanf(lines[1].c_str(), "Password start: %d", &start);
    sscanf(lines[2].c_str(), "Password length: %d", &length);

    int pos=0, len=1;
    
    while((int)password.size()<=start+length){

        auto str=password.substr(pos,len);
        reverse(str.begin(), str.end());
        password+=str;
        pos++;
        len++;
    }
    cout << password.substr(start-1, length) << '\n';
}

char getLetter(ll pos, string& seed){
    ll seedLen=seed.size();
    if (pos<seedLen){
        return seed[pos];
    }
    ll n=ceil((-1+sqrt(1-8*(seedLen-pos-1)))/2.0);
    ll prevLen=seedLen+((n*(n-1))/2);
    ll k=pos-prevLen;

    return getLetter(2*n-k-2, seed);
}

void day8Part2(){
    auto lines=readLines("day08.txt");
    string password;
    ll start, length;
    stringstream ss(lines[0]);
    ss >> password >> password;
    sscanf(lines[1].c_str(), "Password start: %lld", &start);
    sscanf(lines[2].c_str(), "Password length: %lld", &length);
    start+=100000000000000;
    for (ll i=start-1;i<start+length-1;i++){
        cout << getLetter(i, password);
    }
    cout << '\n';
}

void day8(){
    day8Part1();
    day8Part2();
}