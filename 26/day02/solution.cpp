#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 p1() {
  ifstream f("input.txt");
  string prog;
  getline(f, prog);

  string waypoints = "roygbvroygbv";
  char cur = 'r';
  i64 ans = 0;
  for (int i = 0; i < prog.length(); i++) {
    auto it_cur = find(waypoints.begin(), waypoints.end(), cur);
    auto it_end = find(it_cur + 1, waypoints.end(), prog[i]);
    ans += it_end - it_cur;
    cur = prog[i];
  }
  return ans;
}

i64 p2() {
  ifstream f("input.txt");
  string prog;
  getline(f, prog);

  map<char, int> cnt;
  for (char c : prog) {
    cnt[c]++;
  }

  string optimal = "rvbgyo";
  i64 ans = 6 * cnt['r'];
  for (int i = 1; i < optimal.length(); i++) {
    if (cnt[optimal[i]] > 0) // in case all the letters don't appear
      ans += 5 + (cnt[optimal[i]] - 1) * 6;
  }

  return ans;
}

int main() {

  cout << "Part 1: " << p1() << '\n';
  cout << "Part 2: " << p2() << '\n';

  return 0;
}
