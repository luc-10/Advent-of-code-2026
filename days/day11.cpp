#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"

typedef long long ll;

#define st first
#define ed second

ll executeLine(string& line, ll acc){
    ll num1;
    if (line.find("if")!=string::npos){
        int end=line.find_last_of("-0123456789");
        int start=line.find_last_not_of("-0123456789", end);

        ll num2 = stoll(line.substr(start+1, end-start));
        if (sscanf(line.c_str(), "acc = acc + %lld", &num1)){
            if (line.find(">")!=string::npos){
                if (acc>num2) return acc+num1;
                else return acc;
            } else {
                if (acc<num2) return acc+num1;
                else return acc;
            }
        }

        if (sscanf(line.c_str(), "acc = %lld - acc", &num1)){
            if (line.find(">")!=string::npos){
                if (acc>num2) return num1-acc;
                else return acc;
            } else {
                if (acc<num2) return num1-acc;
                else return acc;
            }

        }

    } else {

        if (sscanf(line.c_str(), "acc = acc + %lld", &num1)){
            return acc+num1;
        }

        if (sscanf(line.c_str(), "acc = %lld - acc", &num1)){
            return num1-acc;
        }


    }
    return acc;
}

void day11Part1(){
    vector<string> lines=readLines("day11.txt");
    ll acc=2026;
    for (auto& line: lines){
        acc=executeLine(line,acc);
    }
    cout << acc << '\n';
}

vector<pair<ll,ll>> reverseExecute(string& line, vector<pair<ll,ll>> & vals){
    vector<pair<ll,ll>> newVals;
    ll num1;
    if (line.find("if")!=string::npos){
        
        int end=line.find_last_of("-0123456789");
        int start=line.find_last_not_of("-0123456789", end);

        ll num2 = stoll(line.substr(start+1, end-start));
        if (sscanf(line.c_str(), "acc = acc + %lld", &num1)){

            if (line.find(">")!=string::npos){
                for (const auto& interval: vals){
                    if (interval.ed>num2+num1){
                        newVals.push_back({max(interval.st-num1, num2+1),interval.ed-num1});
                    }
                    if (interval.st<=num2){
                        newVals.push_back({interval.st, min(interval.ed, num2)});
                    }
                }

            } else {
                for (const auto& interval: vals){
                    if (interval.st<num2+num1){
                        newVals.push_back({interval.st-num1, min(interval.ed-num1, num2-1)});
                    }
                    if (interval.ed>=num2){
                        newVals.push_back({max(interval.st, num2), interval.ed});
                    }
                }
            }
        } 
        if (sscanf(line.c_str(), "acc = %lld - acc", &num1)){
            if (line.find(">")!=string::npos){
                for (const auto& interval: vals){
                    if (interval.st<num1-num2){
                        newVals.push_back({max(num1-interval.ed, num2+1),num1-interval.st});
                    }
                    if (interval.st<=num2){
                        newVals.push_back({interval.st, min(interval.ed, num2)});
                    }
                }
            } else {
                for (const auto& interval: vals){
                    if (interval.ed>num1-num2){
                        newVals.push_back({num1-interval.ed, min(num1-interval.st, num2-1)});
                    }
                    if (interval.ed>=num2){
                        newVals.push_back({max(interval.st, num2), interval.ed});
                    }
                }
            }

        }

    } else {
        if (sscanf(line.c_str(), "acc = acc + %lld", &num1)){
            for (const auto& interval: vals){
                newVals.push_back({interval.st-num1, interval.ed-num1});
            }
        } else if (sscanf(line.c_str(), "acc = %lld - acc", &num1)){

            for (const auto& interval: vals){
                newVals.push_back({num1-interval.ed, num1-interval.st});
            }
        }


    }
    return newVals;
}

vector<pair<ll,ll>> mergeIntervals(vector<pair<ll,ll>>& intervals){
    vector<pair<ll,ll>> ret(1);
    sort(intervals.begin(), intervals.end());
    ret[0]=intervals[0];
    int n=intervals.size();
    for (int i=1;i<n;i++){
        if (ret.back().ed==intervals[i].st-1){
            ret.back().ed=intervals[i].ed;
        } else {
            ret.push_back(intervals[i]);
        }
    }
    return ret;
}

void day11Part2(){
    vector<string> lines=readLines("day11.txt");
    reverse(lines.begin(), lines.end());

    vector<pair<ll,ll>> intervals={{2026, 2026}};
    for (auto& line: lines){
        intervals=reverseExecute(line, intervals);
        intervals=mergeIntervals(intervals);
    }
    ll sum=0;
    for (const auto& p: intervals){
        sum+=p.ed-p.st+1;
    }
    cout << sum << '\n';
}

void day11(){
    day11Part1();
    day11Part2();
}