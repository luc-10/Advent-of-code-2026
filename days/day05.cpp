#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

int decToOct(int n){
    int mul=1;
    int ret=0;
    while(n>0){
        ret+=(n%8)*mul;
        n/=8;
        mul*=10;
    }
    return ret;
}

int applyOp(int num, string& op){
    int num1, num2;
    int pos=-1;
    if (sscanf(op.c_str(), "[%d]%n", &num1, &pos)==1 && pos==(int)op.size()){
        string s=to_string(num);
        s+=to_string(num1);
        return stoi(s);
    }
    pos=-1;
    if (sscanf(op.c_str(), "[*%d]%n", &num1, &pos)==1 && pos==(int)op.size()){
        return num*num1;
    }

    pos=-1;

    if (sscanf(op.c_str(), "[/%d]%n", &num1, &pos)==1 && pos==(int)op.size()){
        return num/num1;
    }

    pos=-1;

    if (sscanf(op.c_str(), "[%d->%d]%n", &num1, &num2, &pos)==2 && pos==(int)op.size()){
        string s=to_string(num);
        for (int i=0;i<(int)s.size();i++){
            if (s[i]==num1+'0') s[i]=num2+'0';
        }
        return stoi(s);

    }
    pos=-1;
    if (op=="[oct]"){
        return decToOct(num);
    }
    
    pos=-1;
    if (op=="[bksp]"){
        string s=to_string(num);
        s.pop_back();
        if (s==""){
            s.push_back('0');
        }
        return stoi(s);
    }
    return 0;
}

void day5Part1(){
    vector<string> ops = readWords("day05.txt");
    while (ops.back()[ops.back().size()-1]!=']') ops.back().pop_back();
    queue<int> q;
    q.push(0);
    unordered_map<int, bool> visited;
    visited[0]=true;
    int n=3;
    int sum=0;
    for (int i=0;i<n;i++){
        int m=q.size();
        for (int j=0;j<m;j++){
            auto curr=q.front();
            q.pop();
            for (auto& op: ops){

                int next=applyOp(curr, op);
                if (!visited[next]){
                    sum+=next;
                    visited[next]=true;
                    q.push(next);
                }
            }
        }
    }
    cout << sum << '\n';
}

void day5Part2(){    
    vector<string> ops = readWords("day05.txt");
    while (ops.back()[ops.back().size()-1]!=']') ops.back().pop_back();
    queue<int> q;
    q.push(0);
    unordered_map<int, bool> visited;
    visited[0]=true;
    int sum=0;
    while(!q.empty()){
        auto curr=q.front();
        q.pop();
        for (auto& op: ops){
            int next=applyOp(curr, op);

            if (to_string(next).size()>4 || visited[next]) continue;

            sum+=next;
            visited[next]=true;
            q.push(next);
        }
    }
    cout << sum << '\n';
}

void day5(){
    day5Part1();
    day5Part2();
}