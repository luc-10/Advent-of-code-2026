#include <bits/stdc++.h>
#include "../days.hpp"
#include "../utils/readFiles.hpp"
#include <z3++.h>

struct node{
    string from;
    string op;
    tuple<int,int,string,string> info;
};

unordered_map<string, node> createMap(vector<string>& lines){

    unordered_map<string, node> m;
    for (auto &line: lines){
        stringstream ss(line);

        string from, s;
        ss >> from >> s >> s;
        if (s=="at"){
            int num1, num2;
            ss >> s;
            sscanf(s.c_str(), "%d,%d", &num1, &num2);
            m[from]={from, "at", {num1, num2, "", ""}};
        } else if (s=="between"){
            string s1, s2;
            ss >>s1 >> s >> s2;
            m[from]={from, "between", {0, 0, s1, s2}};
        } else {

            int num1, num2;
            sscanf(s.c_str(), "%d,%d", &num1, &num2);

            string s1;
            ss >> s >> s1;

            m[from]={from, "from", {num1, num2, s1, ""}};

        }
    }
    return m;
}

pair<int,int> dfs(string& curr, unordered_map<string, node> & m){
    node info=m[curr];

    if (info.op=="at"){
        return {get<0>(info.info), get<1>(info.info)};
    } else if (info.op=="from"){
        pair<int,int> nextNode=dfs(get<2>(info.info), m);
        return {nextNode.first+get<0>(info.info), nextNode.second+get<1>(info.info)};
    } else {
        pair<int,int> nextNode1=dfs(get<2>(info.info), m);
        pair<int,int> nextNode2=dfs(get<3>(info.info), m);
        return {(nextNode1.first+nextNode2.first)/2, (nextNode1.second+nextNode2.second)/2};
    }
}

void day7Part1(){
    vector<string> lines=readLines("day07.txt");

    unordered_map<string, node> m=createMap(lines);

    string s="SHOVEL";
    auto coord=dfs(s, m);
    cout << coord.first << ',' << coord.second << '\n';
}

void day7Part2(){
    vector<string> lines=readLines("day07.txt");
    z3::context c;
    z3::solver s(c);
    for (auto& line: lines){
        stringstream ss(line);
        string from, tmp;
        ss >> from >> tmp >> tmp;
        z3::expr fromX = c.real_const((from+"_X").c_str());
        z3::expr fromY = c.real_const((from+"_Y").c_str());
        if (tmp=="at"){
            int num1, num2;
            ss >> tmp;
            sscanf(tmp.c_str(), "%d,%d", &num1, &num2);
            s.add(fromX == num1);
            s.add(fromY == num2);
        } else if (tmp=="between"){
            string s1, s2;
            ss >>s1 >> tmp >> s2;
            z3::expr s1X=c.real_const((s1+"_X").c_str());
            z3::expr s1Y=c.real_const((s1+"_Y").c_str());
            z3::expr s2X=c.real_const((s2+"_X").c_str());
            z3::expr s2Y=c.real_const((s2+"_Y").c_str());

            s.add(fromX == (s1X+s2X)/2);
            s.add(fromY == (s1Y+s2Y)/2);
        } else {

            int num1, num2;
            sscanf(tmp.c_str(), "%d,%d", &num1, &num2);

            string s1;
            ss >> tmp >> s1;


            z3::expr s1X=c.real_const((s1+"_X").c_str());
            z3::expr s1Y=c.real_const((s1+"_Y").c_str());

            s.add(fromX == s1X+num1);
            s.add(fromY == s1Y+num2);

        }
    }


    if (s.check()==z3::sat){
        z3::model m = s.get_model();
        z3::expr xx=c.real_const("X_X");
        z3::expr xy=c.real_const("X_Y");
        cout << m.eval(xx).get_numeral_int() << ',' << m.eval(xy).get_numeral_int() << '\n';
    }

}

void day7(){
    day7Part1();
    day7Part2();
}