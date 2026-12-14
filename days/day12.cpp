#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

typedef long long ll;

struct Room{
    vector<string> recursive;
    vector<string> mundane;
    vector<vector<ll>> dists;
};

const ll LLINF=(1ll << 60);

#define readingRoomName 0
#define readingRecursive 1
#define readingMundane 2

map<char, Room> getRooms(vector<string>& lines){
    map<char, Room> room;
    int reading=readingRoomName;
    char roomName=' ';
    vector<string> recursiveRoom;
    vector<string> mundaneRoom;
    for (auto& line: lines){
        if (line.size()>0){
            if (reading==readingRoomName){
                roomName=line[line.size()-3];
                reading=(reading+1)%3;
            } else if (reading==readingRecursive){
                recursiveRoom.push_back(line);
                if (recursiveRoom.size()==line.size()) reading=(reading+1)%3;
            } else if (reading==readingMundane){
                mundaneRoom.push_back(line);
                if (mundaneRoom.size()==line.size()) {
                    reading=(reading+1)%3;
                    Room r;
                    r.recursive=recursiveRoom;
                    r.mundane=mundaneRoom;
                    room[roomName]=r;
                    roomName=0;
                    recursiveRoom.clear();
                    mundaneRoom.clear();
                }

            }
        }

    }
    return room;
}

int calcDistance(vector<string>& mat, pair<int,int> from, pair<int,int> to){
    queue<pair<int,int>> q;
    q.push(from);
    vector<vector<bool>> visited(mat.size(), vector<bool>(mat.size(), 0));
    int toPop=1;
    int dist=0;
    visited[from.first][from.second]=1;
    while (!q.empty()){
        auto curr=q.front();
        q.pop();
        if (curr==to) return dist;
        toPop--;
        if (curr.first>0 && !visited[curr.first-1][curr.second] && mat[curr.first-1][curr.second]!='#') {
            visited[curr.first-1][curr.second]=1;
            q.push({curr.first-1,curr.second});
        }        
        if (curr.first<(int)mat.size()-1 && !visited[curr.first+1][curr.second] && mat[curr.first+1][curr.second]!='#') {
            visited[curr.first+1][curr.second]=1;
            q.push({curr.first+1,curr.second});
        }        
        if (curr.second>0 && !visited[curr.first][curr.second-1] && mat[curr.first][curr.second-1]!='#') {
            visited[curr.first][curr.second-1]=1;
            q.push({curr.first,curr.second-1});
        }        
        if (curr.second<(int)mat.size()-1 && !visited[curr.first][curr.second+1] && mat[curr.first][curr.second+1]!='#') {
            visited[curr.first][curr.second+1]=1;
            q.push({curr.first,curr.second+1});
        }
        if (toPop==0) {
            toPop=q.size();
            dist++;
        }
    }

    return 0;
}

void getPaths(Room& r){
    vector<pair<int,int>> coords={{0, r.mundane.size()/2}, {r.mundane.size()/2, 0}, {r.mundane.size()-1, r.mundane.size()/2},  {r.mundane.size()/2, r.mundane.size()-1}};
    string dirs="NWSE";
    vector<vector<ll>> dists(4, vector<ll>(4, LLINF));
    r.dists=dists;

    for (int from=0;from<4;from++){
        for (int to=0;to<4;to++){
            if (from!=to){
                auto d=calcDistance(r.mundane, coords[from], coords[to]);
                if (d){
                    r.dists[from][to]=d;
                }
            }
        }
    }

}

pair<int,int> doorCell(int n, int d){
    if (d==0) return {0, n/2};
    if (d==1) return {n/2, 0};
    if (d==2) return {n-1, n/2};
    if (d==3) return {n/2, n-1};
    return {0,0};
}

map<char, vector<vector<ll>>> nextLev(map<char, Room>& rooms, map<char, vector<vector<ll>>>& curr){
    map<char, vector<vector<ll>>> next;
    vector<int> di={-1,0,1,0};
    vector<int> dj={0,-1,0,1};
    for (auto& p: rooms){
        vector<string>& g=p.second.recursive;
        int n=g.size();

        vector<vector<ll>> t(4, vector<ll>(4, LLINF));

        for (int from=0;from<4;from++){
            vector<vector<vector<ll>>> dist(n, vector<vector<ll>>(n, vector<ll>(4, LLINF)));
            auto start=doorCell(n, from);
            dist[start.first][start.second][from]=0;
            bool changed=true;
            while (changed){
                changed=false;
                for (int i=0;i<n;i++){
                    for (int j=0;j<n;j++){
                        for (int d=0;d<4;d++){
                            if (dist[i][j][d]==LLINF) continue;
                            ll cd=dist[i][j][d];
                            vector<vector<ll>> &ct = curr[g[i][j]];
                            for (int k=0;k<4;k++){
                                if (k!=d && ct[d][k]<LLINF && cd+ct[d][k]<dist[i][j][k]){
                                    dist[i][j][k]=cd+ct[d][k];
                                    changed=true;
                                }
                            }

                            int ni=i+di[d];
                            int nj=j+dj[d];
                            if (ni>=0 && ni<n && nj>=0 && nj<n && cd+1<dist[ni][nj][(d+2)%4]){
                                dist[ni][nj][(d+2)%4]=cd+1;
                                changed=true;
                            }
                        }
                    }
                }
            }
            for (int to=0;to<4;to++){
                if (from!=to){
                    auto end=doorCell(n, to);
                    t[from][to]=dist[end.first][end.second][to];
                }
            }
        }
        next[p.first]=t;
    }
    return next;
}

void day12Part1(){
    auto lines=readLines("day12.txt");
    auto room=getRooms(lines);
    map<char, vector<vector<ll>>> curr;
    for (auto& p: room){
        getPaths(p.second);
        curr[p.first]=p.second.dists;
    }

    for (int i=0;i<=8;i++){
        curr=nextLev(room, curr);
    }

    cout << curr['T'][1][3] << '\n';

}
void day12Part2(){

}

void day12(){
    day12Part1();
    day12Part2();
}