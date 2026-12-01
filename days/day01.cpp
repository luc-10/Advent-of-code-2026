#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

using namespace std;

vector<pair<int,int>> getOccurrencesVector(vector<int>& nums){
    unordered_map<int,int> occurrences;
    for (int num: nums){
        occurrences[num]++;
    }
    vector<pair<int,int>> arr(0);

    for (const auto p: occurrences){
        arr.push_back(p);
    }
    return arr;
}

void day1Part1(){


    vector<int> nums=readInts("day01.txt");

    auto arr=getOccurrencesVector(nums);

    sort(arr.begin(), arr.end(), [](const auto & p1, const auto & p2){
        return p1.second > p2.second;
    });


    cout << arr[0].first * arr[1].first * arr[2].first << '\n';

}

void day1Part2(){

    vector<int> nums=readInts("day01.txt");
    auto arr=getOccurrencesVector(nums);

    sort(arr.begin(), arr.end(), [](const auto & p1, const auto & p2){
        return p1.second < p2.second;
    });

    cout << arr[0].first * arr[1].first * arr[2].first << '\n';
    

}


void day1(){
    day1Part1();
    day1Part2();
}