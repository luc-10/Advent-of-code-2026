#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

using namespace std;

int getSquares(vector<string>& mat, pair<int,int> coord1, pair<int,int> coord2){
    pair<int,int> dist={coord1.first-coord2.first, coord1.second-coord2.second};
    pair<int,int> rotatedDist={-dist.second, dist.first};

    int n=mat.size();
    int m=mat[0].size();
    int squares=0;
    if (coord1.first+rotatedDist.first>=0 && coord1.first+rotatedDist.first<n && 
        coord1.second+rotatedDist.second>=0 && coord1.second+rotatedDist.second<m && 
        coord2.first+rotatedDist.first>=0 && coord2.first+rotatedDist.first<n && 
        coord2.second+rotatedDist.second>=0 && coord2.second+rotatedDist.second<m && 
        mat[coord1.first+rotatedDist.first][coord1.second+rotatedDist.second]=='#' && 
        mat[coord2.first+rotatedDist.first][coord2.second+rotatedDist.second]=='#'
    ) squares++;


    if (coord1.first-rotatedDist.first>=0 && coord1.first-rotatedDist.first<n && 
        coord1.second-rotatedDist.second>=0 && coord1.second-rotatedDist.second<m && 
        coord2.first-rotatedDist.first>=0 && coord2.first-rotatedDist.first<n && 
        coord2.second-rotatedDist.second>=0 && coord2.second-rotatedDist.second<m && 
        mat[coord1.first-rotatedDist.first][coord1.second-rotatedDist.second]=='#' && 
        mat[coord2.first-rotatedDist.first][coord2.second-rotatedDist.second]=='#'
    ) squares++;

    return squares;

}

void day3Part1(){
    auto mat = readLines("day03.txt");
    int n=mat.size(), m=mat[0].size();;
    int squareCount=0;
    for (int i=0;i<n;i++){
        for (int j=0;j<m-1;j++){
            for (int k=j+1;k<m;k++){
                if (mat[i][j]=='#' && mat[i][k]=='#'){
                    int side=k-j;
                    if (i+side<n && mat[i+side][j]=='#' && mat[i+side][k]=='#') squareCount++;
                }
            }
        }
    }

    cout << squareCount << '\n';
}

void day3Part2(){
    auto mat=readLines("day03.txt");
    int n=mat.size(), m=mat[0].size();
    int squareCount=0;
    for (int i1=0;i1<n;i1++){
        for(int j1=0;j1<m;j1++){
            if (mat[i1][j1]!='#') continue;
            for (int i2=0;i2<n;i2++){
                for (int j2=0;j2<m;j2++){
                    if ((i1!=i2 || j1!=j2) && mat[i1][j1]=='#' && mat[i2][j2]=='#') squareCount+=getSquares(mat, {i1, j1}, {i2, j2});
                }
            }
        }
    }

    cout << squareCount/8 << '\n';
}

void day3(){
    day3Part1();
    day3Part2();
}