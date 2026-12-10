#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

typedef long long ll;

vector<vector<string>> getRegions(vector<string>& lines){
    vector<vector<string>> regions(1, vector<string>(0));
    int index=0;
    for (auto& s: lines){
        if (s.size()==0){
            index++;
            vector<string> newRegion(0);
            regions.push_back(newRegion);
        } else {
            regions[index].push_back(s);
        }
    }
    return regions;
}

int getDist(vector<string>& mat, int i, int j){
    queue<pair<int,int>> q;
    q.push({i,j});
    vector<vector<bool>> visited(mat.size(), vector<bool>(mat[0].size()));
    int toPop=1, dist=0;
    while(!q.empty()){
        auto curr=q.front();
        i=curr.first, j=curr.second;
        q.pop();
        toPop--;
        if (mat[i][j]=='S') return dist;

        if (!visited[i+1][j] && mat[i+1][j]!='#'){
            q.push({i+1,j});
            visited[i+1][j]=true;
        }
        if (!visited[i-1][j] && mat[i-1][j]!='#'){
            q.push({i-1,j});
            visited[i-1][j]=true;
        }
        if (!visited[i][j-1] && mat[i][j-1]!='#'){
            q.push({i,j-1});
            visited[i][j-1]=true;
        }
        if (!visited[i][j+1] && mat[i][j+1]!='#'){
            q.push({i,j+1});
            visited[i][j+1]=true;
        }
        if (toPop==0){
            toPop=q.size();
            dist++;
        }
    }
    return 0;
}

void day10Part1(){
    auto lines=readLines("day10.txt");
    auto regions=getRegions(lines);
    ll mul=1;
    for (vector<string>& region: regions){
        ll sum=0;
        int n=region.size(), m=region[0].size();
        for (int i=0;i<n;i++){
            for (int j=0;j<m;j++){
                if (region[i][j]=='@') sum+=getDist(region, i, j);
            }
        }
        mul*=sum;
    }
    cout << mul << '\n';

}

void bfs(vector<string>& mat, int i, int j, vector<vector<int>> & dist){
    queue<pair<int,int>> q;
    dist[i][j]=0;
    q.push({i,j});
    while (!q.empty()){
        auto curr=q.front();
        i=curr.first, j=curr.second;
        q.pop();

        if (dist[i+1][j]==-1 && mat[i+1][j]!='#'){
            q.push({i+1,j});
            dist[i+1][j]=dist[i][j]+1;
        }
        if (dist[i-1][j]==-1 && mat[i-1][j]!='#'){
            q.push({i-1,j});
            dist[i-1][j]=dist[i][j]+1;
        }
        if (dist[i][j-1]==-1 && mat[i][j-1]!='#'){
            q.push({i,j-1});
            dist[i][j-1]=dist[i][j]+1;
        }
        if (dist[i][j+1]==-1 && mat[i][j+1]!='#'){
            q.push({i,j+1});
            dist[i][j+1]=dist[i][j]+1;
        }
    }
}

vector<vector<int>> calcDist(vector<string>& mat){
    int n=mat.size(), m=mat[0].size();
    vector<vector<int>> dist(n, vector<int>(m, -1));
    for (int i=0;i<n;i++){
        for (int j=0;j<m;j++){
            if (mat[i][j]=='S'){
                bfs(mat, i, j, dist);
            }
        }
    }
    return dist;
}


struct node{
    vector<pair<int,int>> positions;
    int steps;
    int dist;
    bool operator<(const node& other) const {
        return steps+dist>other.steps+other.dist;
    }
};
node createNode(vector<pair<int,int>> pos, vector<vector<int>> & dist, int steps){
    node n;
    n.positions=pos;
    n.dist=dist[pos[0].first][pos[0].second];
    for (const auto& p: pos){
        n.dist=max(n.dist, dist[p.first][p.second]);
    }
    n.steps=steps;
    return n;
}

vector<pair<int,int>> calcNewPos(vector<pair<int,int>> pos, int di, int dj, vector<string> & mat){
    vector<pair<int,int>> newPos(0);
    for (const auto& p: pos){
        int i=p.first, j=p.second;

        if (mat[i+di][j+dj]=='#'){
            newPos.push_back(p);
        } else {
            newPos.push_back({i+di, j+dj});
        }
    }
    return newPos;
}

int aStar(vector<string>& mat, vector<vector<int>> & dist){
    int n=mat.size(), m=mat[0].size();
    priority_queue<node> pq;
    vector<pair<int,int>> pos;
    for (int i=0;i<n;i++){
        for (int j=0;j<m;j++){
            if (mat[i][j]=='@'){
                pos.push_back({i,j});
            }
        }
    }
    map<vector<pair<int,int>>,bool> visited;
    pq.push(createNode(pos, dist, 0));

    while (!pq.empty()){
        auto curr=pq.top();
        pq.pop();

        pos=curr.positions;
        if (curr.dist==0){
            return curr.steps;search
        }
        if (visited[pos]) continue;
        visited[pos]=true;
        vector<pair<int,int>> newPos(0);
        auto nextPos=calcNewPos(pos, 0, 1, mat);
        if (!visited[nextPos]){
            auto nextNode=createNode(nextPos, dist, curr.steps+1);
            pq.push(nextNode);
        }
        nextPos=calcNewPos(pos, 0, -1, mat);
        if (!visited[nextPos]){
            auto nextNode=createNode(nextPos, dist, curr.steps+1);
            pq.push(nextNode);
        }
        nextPos=calcNewPos(pos, -1, 0, mat);
        if (!visited[nextPos]){
            auto nextNode=createNode(nextPos, dist, curr.steps+1);
            pq.push(nextNode);
        }
        nextPos=calcNewPos(pos, 1, 0, mat);
        if (!visited[nextPos]){
            auto nextNode=createNode(nextPos, dist, curr.steps+1);
            pq.push(nextNode);
        }


    }

    return 0;

}


void day10Part2(){
    auto lines=readLines("day10.txt");
    auto regions=getRegions(lines);
    ll mul=1;
    for (vector<string>& region: regions){
        auto dists=calcDist(region);

        mul*=aStar(region, dists);

    }

    cout << mul << '\n';

}

void day10(){
    day10Part1();
    day10Part2();
}