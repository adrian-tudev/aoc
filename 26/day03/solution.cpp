#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

using inp_type = vector<string>;

i64 part1(inp_type map) {
  i64 ans = 0;
  for (int k = 1; k < map.size(); k++) {
    for (int i = 0; i < map.size() - k; i++) {
      for (int j = 0; j < map.size() - k; j++) {
        string corners = "";
        corners += map[i][j];
        corners += map[i + k][j];
        corners += map[i][j + k];
        corners += map[i + k][j + k];
        if (corners == "####")
          ans++;
      }
    }
  }

  return ans;
}

i64 part2(inp_type map) {
  i64 ans = 0;
  for (int k = 1; k < map.size(); k++) {
    for (int i = 0; i < map.size() - k; i++) {
      for (int j = 0; j < map.size() - k; j++) {
        for (int offset = 0; offset < k; offset++) {
          string corners = "";
          corners += map[i][j + offset];
          corners += map[i + offset][j + k];
          corners += map[i + k - offset][j];
          corners += map[i + k][j + k - offset];
          if (corners == "####")
            ans++;
        }
      }
    }
  }
  return ans;
}

inp_type input() {
  ifstream f("input.txt");
  string s;
  vector<string> map;
  while (getline(f, s)) {
    map.push_back(s);
  }
  return map;
}

int main() {

  cout << "Part 1: " << part1(input()) << endl;
  cout << "Part 2: " << part2(input()) << endl;

  return 0;
}
