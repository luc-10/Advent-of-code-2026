#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

vector<vector<int>> buildGraph(vector<string>& lines){
    vector<vector<int>> g(0, vector<int>(0));

    for (const auto& line: lines){
        int num1;
        auto pos=line.find('-');

        num1=stoi(line.substr(0, pos));
        if ((int)g.size()<=num1) g.resize(num1+1);

        stringstream ss(line.substr(pos+1));
        string s;
        while(getline(ss,s,',')){
            int num2=stoi(s);
            if ((int)g.size()<=num2) g.resize(num2+1);
            g[num1].push_back(num2);
            g[num2].push_back(num1);
        }
    }
    return g;
}

vector<int> getDistVector(vector<vector<int>> & g, int node){
    vector<int> dist(g.size(),-1);
    queue<int> q;
    q.push(node);
    int d=1;
    dist[node]=0;
    int toPop=1;
    while(!q.empty()){
        auto curr=q.front();
        q.pop();

        toPop--;
        for (int next: g[curr]){
            if (dist[next]==-1){
                dist[next]=d;
                q.push(next);
            }
        }
        if (toPop==0){
            toPop=q.size();
            d++;
        }
    }
    return dist;
}

vector<vector<int>> buildMatrix(vector<vector<int>> & g){
    auto dist=getDistVector(g, 1);
    int n=g.size();


    int side=sqrt(count_if(dist.begin(), dist.end(), [](int x){
        return x!=-1;
    }));

    vector<vector<int>> mat(side, vector<int>(side));
    int i=0;
    for (;i<n;i++){
        if (g[i].size()==2){
            break;
        }
    }
    unordered_map<int,bool> used;
    mat[0][0]=i;
    used[i]=true;
    for (int col=1;col<side-1; col++){
        for (int j: g[i]){
            if (g[j].size()==3 && !used[j]){
                mat[0][col]=j;
                used[j]=true;
                i=j;
                break;
            }
        }
    }
    for (int j: g[mat[0][side-2]]){
        if (g[j].size()==2){
            mat[0][side-1]=j;
            used[j]=true;
            break;
        }
    }
    for (int i=1;i<side-1;i++){
        for (int adj: g[mat[i-1][0]]){
            if (g[adj].size()==3 && !used[adj]){
                mat[i][0]=adj;
                used[adj]=true;
            }
        }

        for (int adj: g[mat[i-1][side-1]]){
            if (g[adj].size()==3 && !used[adj]){
                mat[i][side-1]=adj;
                used[adj]=true;
            }
        }


        for (int j=1;j<side-1;j++){
            for (int k: g[mat[i][j-1]]){

                if (!used[k] && find(g[mat[i-1][j]].begin(), g[mat[i-1][j]].end(), k)!=g[mat[i-1][j]].end()){
                    used[k]=true;
                    mat[i][j]=k;
                }
            }
        }
    }

    for (int j=1;j<side-1;j++){
        for (int k: g[mat[side-2][j]]){
            if (!used[k]) {
                mat[side-1][j]=k;
            }
        }
    }

    for (int adj: g[mat[side-2][0]]){
        if (!used[adj] && find(g[mat[side-1][1]].begin(), g[mat[side-1][1]].end(), adj)!=g[mat[side-1][1]].end()){
            mat[side-1][0]=adj;
        } 
    }

    for (int adj: g[mat[side-2][side-1]]){
        if (!used[adj] && find(g[mat[side-1][side-2]].begin(), g[mat[side-1][side-2]].end(), adj)!=g[mat[side-1][side-2]].end()){
            mat[side-1][side-1]=adj;
        } 
    }
    return mat;
}

void rotateMatrix(vector<vector<int>> & m){
    int n=m.size();
    for (int i=0;i<n;i++){
        for (int j=i+1;j<n;j++) {
            swap(m[i][j], m[j][i]);
        }
    }
    for (int i=0;i<n;i++){
        reverse(m[i].begin(), m[i].end());
    }
}

void flipMatrix(vector<vector<int>> & m){
    int n=m.size();
    for (int i=0;i<n;i++){
        for (int j=0;j<n/2;j++){
            swap(m[i][j], m[i][n-1-j]);
        }
    }
}

pair<int,int> find(vector<vector<int>> & mat, int num){
    int n=mat.size();
    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            if (mat[i][j]==num) return {i,j};
        }
    }
    return {-1,-1};
}

//This probably works only with my input
bool check(vector<vector<int>> & mat){
    auto c1=find(mat, 1);
    auto c2=find(mat, 2);
    auto c3=find(mat, 3);

    if (c3.first>c1.first && c3.second>c1.second && c2.second>c3.second && c2.first<c1.first) return true;

    return false;
}

void day6Part1(){
    vector<string> lines=readLines("day06.txt");
    auto g=buildGraph(lines);

    vector<vector<int>> dists(0, vector<int>(0));
    int n=g.size();
    for (int i=1;i<n;i++){
        if (g[i].size()==2){
            dists.push_back(getDistVector(g, i));
        }
    }

    for (int i=1;i<n;i++){
        if (dists[0][i]!=-1 && dists[0][i]==dists[1][i] && dists[0][i]==dists[2][i] && dists[0][i]==dists[3][i]){
            cout << i << '\n';
            break;
        }
    }

}

void day6Part2(){

    vector<string> lines=readLines("day06.txt");
    auto g=buildGraph(lines);
    vector<vector<int>> mat=buildMatrix(g);
    for (int i=0;i<4;i++){
        if (check(mat)) {

            pair<int,int> c1 = find(mat, 1);
            pair<int,int> diff={47-c1.first, 30-c1.second};
            pair<int,int> c2026 = find(mat, 2026);
            c2026.first+=diff.first;
            c2026.second+=diff.second;
            cout << c2026.first << ',' << c2026.second << '\n';
            break;
        }

        rotateMatrix(mat);

    }

    if (!check(mat)){
        flipMatrix(mat);

        for (int i=0;i<4;i++){

            if (check(mat)) {

                pair<int,int> c1 = find(mat, 1);
                pair<int,int> diff={47-c1.first, 30-c1.second};
                pair<int,int> c2026 = find(mat, 2026);
                c2026.first+=diff.first;
                c2026.second+=diff.second;
                cout << c2026.first << ',' << c2026.second << '\n';
                break;
            }

            rotateMatrix(mat);

        }

    }

}

void day6(){
    day6Part1();
    day6Part2();
}