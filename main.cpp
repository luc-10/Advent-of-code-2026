#include <bits/stdc++.h>
#include "days.hpp"
using namespace std;

int main(int argc, char** argv){
    //ios_base::sync_with_stdio(false);
    //cin.tie(NULL);

    if (argc<2 || argc>2){
        cerr << "Use: " << argv[0] << " <day><Part>\n";
        return 1;
    }

    string dayPart = argv[1];

    map<string, function<void()>> m={
        {"day1", day1},
        {"day1Part1", day1Part1},
        {"day1Part2", day1Part2},

        {"day2", day2},
        {"day2Part1", day2Part1},
        {"day2Part2", day2Part2},

        {"day3", day3},
        {"day3Part1", day3Part1},
        {"day3Part2", day3Part2},

        {"day4", day4},
        {"day4Part1", day4Part1},
        {"day4Part2", day4Part2},

        {"day5", day5},
        {"day5Part1", day5Part1},
        {"day5Part2", day5Part2},

        {"day6", day6},
        {"day6Part1", day6Part1},
        {"day6Part2", day6Part2},

        {"day7", day7},
        {"day7Part1", day7Part1},
        {"day7Part2", day7Part2},

        {"day8", day8},
        {"day8Part1", day8Part1},
        {"day8Part2", day8Part2},

        {"day9", day9},
        {"day9Part1", day9Part1},
        {"day9Part2", day9Part2},

        {"day10", day10},
        {"day10Part1", day10Part1},
        {"day10Part2", day10Part2},

        {"day11", day11},
        {"day11Part1", day11Part1},
        {"day11Part2", day11Part2},

        {"day12", day12},
        {"day12Part1", day12Part1},
        {"day12Part2", day12Part2}
    };

    auto it = m.find(dayPart);
    if (it==m.end()){
        cout << "Day not valid: " << dayPart << '\n';
        return 1;
    }

    it->second();



    return 0;
}