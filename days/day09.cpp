#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

set<char> blocksRight={'L', 'F', '|', '#'};
set<char> blocksUp={'L', 'J', '-', '#'};
set<char> blocksLeft={'7', 'J', '|', '#'};
set<char> blocksDown={'7', 'F', '-', '#'};


set<char> goesRight={'L', 'F', '-'};
set<char> goesUp={'L', 'J', '|'};
set<char> goesLeft={'7', 'J', '-'};
set<char> goesDown={'7', 'F', '|'};

vector<vector<vector<char>>> options;

bool isGood(vector<string> & mat, int i, int j){
    int n=mat.size(), m=mat[0].size();
    if (mat[i][j]=='L'){

        if (i==0 || blocksUp.contains(mat[i-1][j]) || j==m-1 || blocksRight.contains(mat[i][j+1])) return false;
        if ((i<n-1 && goesUp.contains(mat[i+1][j])) || (j>0 && goesRight.contains(mat[i][j-1]))) return false;
        return true;
    }

    if (mat[i][j]=='F'){
        if (i==n-1 || blocksDown.contains(mat[i+1][j]) || j==m-1 || blocksRight.contains(mat[i][j+1])) return false;
        if ((i>0 && goesDown.contains(mat[i-1][j])) || (j>0 && goesRight.contains(mat[i][j-1]))) return false;
        return true;
    }

    if (mat[i][j]=='7'){
        if (i==n-1 || blocksDown.contains(mat[i+1][j]) || j==0 || blocksLeft.contains(mat[i][j-1])) return false;
        if ((i>0 && goesDown.contains(mat[i-1][j])) || (j<m-1 && goesLeft.contains(mat[i][j+1]))) return false;
        return true;
    }

    if (mat[i][j]=='J'){
        if (i==0 || blocksUp.contains(mat[i-1][j]) || j==0 || blocksLeft.contains(mat[i][j-1])) return false;
        if ((i<n-1 && goesUp.contains(mat[i+1][j])) || (j<m-1 && goesLeft.contains(mat[i][j+1]))) return false;
        return true;
    }
    if (mat[i][j]=='-'){
        if (j==0 || j==m-1 || blocksLeft.contains(mat[i][j-1]) || blocksRight.contains(mat[i][j+1])) return false;
        if ((i>0 && goesDown.contains(mat[i-1][j])) || (i<n-1 && goesUp.contains(mat[i+1][j]))) return false;
        return true;
    }

    if (mat[i][j]=='|'){
        if (i==0 || i==n-1 || blocksUp.contains(mat[i-1][j]) || blocksDown.contains(mat[i+1][j])) return false;
        if ((j>0 && goesRight.contains(mat[i][j-1])) || (j<m-1 && goesLeft.contains(mat[i][j+1]))) return false;
        return true;
    }

    return true;

}

int getTime(char c){
    switch (c){
        case '|':
        return 2;
        case '-':
        return 3;
        case 'F':
        return 5;
        case '7':
        return 7;
        case 'L':
        return 11;
        case 'J':
        return 13;
    }
    return 0;
}

long long calcTime(vector<string> & mat){
    int n=mat.size(), m=mat[0].size();

    long long time=0;

    for (int i=0;i<n;i++){
        for (int j=0;j<m;j++){
            time+=getTime(mat[i][j])*(1+j*1000+i);
        }
    }
    return time;

}

void day9Part1(){
    auto mat=readLines("day09.txt");
    int n=mat.size(), m=mat[0].size();
    bool change=false;
    vector<char> traces={'L', 'F', '7', 'J', '-', '|'};
    do {
        change=false;
        for (int i=0;i<n;i++){
            for (int j=0;j<m;j++){
                if (mat[i][j]=='.'){
                    int goods=0;
                    char best='.';
                    for (char c: traces){
                        mat[i][j]=c;
                        if (isGood(mat, i, j)){
                            goods++;
                            best=c;
                        }
                        if (goods>=2) break;


                    }
                    if (goods==1) {
                        mat[i][j]=best;
                        change=true;
                    } else {
                        mat[i][j]='.';
                    }
                }
            }
        }
    } while (change);

    cout << calcTime(mat) << '\n';
}

pair<int,int> getNext(vector<string>& mat, pair<int,int>& curr, pair<int,int> &prev){
    switch(mat[curr.first][curr.second]){
        case 'L':
        if (prev.first==curr.first-1){
            return {curr.first, curr.second+1};
        } else {
            return {curr.first-1, curr.second};
        }
        case 'F':
        if (prev.first==curr.first+1){
            return {curr.first, curr.second+1};
        } else {
            return {curr.first+1, curr.second};
        }
        case '7':
        if (prev.first==curr.first+1){
            return {curr.first, curr.second-1};
        } else {
            return {curr.first+1, curr.second};
        }
        case 'J':
        if (prev.first==curr.first-1){
            return {curr.first, curr.second-1};
        } else {
            return {curr.first-1, curr.second};
        }
        case '-':
        if (prev.second==curr.second+1){
            return {curr.first, curr.second-1};
        } else {
            return {curr.first, curr.second+1};
        }
        case '|':
        if (prev.first==curr.first+1){
            return {curr.first-1, curr.second};
        } else {
            return {curr.first+1, curr.second};
        }
    }
    return {0,0};
}

vector<char> getOptions(vector<string>& mat, int i, int j){
    vector<char> ret={};
    if (mat[i][j]!='.') return ret;

    
    vector<char> traces={'L', 'F', '7', 'J', '-', '|'};

    for (char c: traces){
        mat[i][j]=c;
        if (isGood(mat,i,j)) ret.push_back(c);
        mat[i][j]='.';
    }

    return ret;

}

bool propagate(vector<string>& mat, bool &c){    
    int n=mat.size(), m=mat[0].size();
    bool change=false;
    c=false;
    do {
        change=false;
        for (int i=0;i<n;i++){
            for (int j=0;j<m;j++){
                if (mat[i][j]=='.'){
                    int goods=0;
                    char best='.';
                    for (char c: options[i][j]){
                        mat[i][j]=c;
                        if (isGood(mat, i, j)){
                            goods++;
                            best=c;
                        }
                        if (goods>=2) break;


                    }
                    if (goods==0) return false;
                    if (goods==1) {
                        mat[i][j]=best;
                        change=true;
                        c=true;
                    } else {
                        mat[i][j]='.';
                    }
                }
            }
        }
    } while (change);

    return true;

}

void updateSureCycles(pair<int,int> &c1, pair<int,int> &c2){
    if (c1.first>c2.first) swap(c1,c2);
    
    if (c1.second>c2.second) swap(c1,c2);

    if (c1.first<c2.first){
        for (char c: goesDown){
            options[c1.first][c1.second].erase(remove(options[c1.first][c1.second].begin(), options[c1.first][c1.second].end(), c), options[c1.first][c1.second].end());
        }

        for (char c: goesUp){
            options[c2.first][c2.second].erase(remove(options[c2.first][c2.second].begin(), options[c2.first][c2.second].end(), c), options[c2.first][c2.second].end());
        }
    }

    if (c1.second<c2.second){
        for (char c: goesRight){
            options[c1.first][c1.second].erase(remove(options[c1.first][c1.second].begin(), options[c1.first][c1.second].end(), c), options[c1.first][c1.second].end());
        }

        for (char c: goesLeft){
            options[c2.first][c2.second].erase(remove(options[c2.first][c2.second].begin(), options[c2.first][c2.second].end(), c), options[c2.first][c2.second].end());
        }
    }
}

pair<int,int> walk(vector<string>& mat, pair<int,int> curr, pair<int,int> prev, vector<vector<bool>>& visited){
    if (visited[curr.first][curr.second]){
        return {-1,-1};
    }
    visited[curr.first][curr.second]=true;
    if (mat[curr.first][curr.second]=='.') return curr;
    return walk(mat, getNext(mat, curr, prev), curr, visited);
}

void findSureCycles(vector<string>& mat){
    int n=mat.size(), m=mat[0].size();
    vector<vector<bool>> visited(n, vector<bool>(m, 0));

    for (int i=0;i<n;i++){
        for (int j=0;j<m;j++){
            if (mat[i][j]!='.' && mat[i][j]!='#' && !visited[i][j]){
                pair<int,int> curr={i,j};
                auto next=getNext(mat, curr, curr);
                auto c1=walk(mat, curr, next, visited);
                if (c1.first==-1) return;
                auto c2=walk(mat, next, curr, visited);
                if (abs(c1.first-c2.first)+abs(c1.second-c2.second) == 1){
                    updateSureCycles(c1, c2);
                }
            }
        }
    }
}

void day9Part2(){
    auto mat=readLines("day09.txt");
    int n=mat.size(), m=mat[0].size();
    options.resize(n);
    for (int i=0;i<n;i++){
        options[i].resize(m);
        for (int j=0;j<m;j++){

            options[i][j]=getOptions(mat,i,j);
        }
    }    
    bool c=true;

    propagate(mat, c);
    c=true;
    while (c){
        findSureCycles(mat);
        propagate(mat, c);
    }

    cout << calcTime(mat) << '\n';

}

void day9(){
    day9Part1();
    day9Part2();
}