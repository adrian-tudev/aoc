#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

using inp_type = vector<string>;

i64 part1(inp_type inp) {
  i64 ans = 0;
  for (auto& line : inp) {
    int n = line.length();
    for (int len = 1; len <= n; len++) {
      string inst = string(len, 'x');
      bool good = true;
      for (int i = 0; i < len; i++) {
        for (int j = i; j < n; j += len) {
          if (line[j] == '?') continue;

          if (inst[i] == 'x')
            inst[i] = line[j];
          else if (inst[i] != line[j]) {
            good = false;
            break;
          }
        }
        if (!good) break;
      }
      if (good) {
        ans += len;
        break;
      }
    }
  }
  return ans;
}

i64 part2(inp_type inp) {
  string barcode = "";
  for (auto& line : inp) {
    barcode += line;
  }

  return part1(vector<string>{barcode});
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
