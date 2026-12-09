#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

string seed;
i64 start, len;

string part1() {
  string pass = seed;
  int i = 0;
  while (pass.length() < start + len) {
    auto op = pass.substr(i, i + 1);
    reverse(op.begin(), op.end());
    pass += op;
    i++;
  }

  return pass.substr(start - 1, len);
}

i64 totalLength(i64 n) {
  return (i64)seed.size() + n * (n + 1) / 2;
}

i64 findStep(i64 p) {
  i64 lo = 1, hi = 1;

  while (totalLength(hi) < p) {
    hi *= 2;
  }

  while (lo < hi) {
    i64 mid = lo + (hi - lo) / 2;

    if (totalLength(mid) >= p)
      hi = mid;
    else
      lo = mid + 1;
  }

  return lo;
}

char getChar(i64 p) {
  i64 m = seed.size();

  while (p > m) {
    i64 n = findStep(p);
    i64 previousLength = totalLength(n - 1);

    i64 offset = p - previousLength;
    p = 2 * n - offset;
  }

  return seed[p - 1];
}

string part2() {
  i64 new_start = start + 100000000000000LL;

  string pass;
  for (i64 i = 0; i < len; i++) {
    pass += getChar(new_start + i);
  }

  return pass;
}

int main() {
  cin >> seed >> start >> len;

  cout << "Part 1: " << part1() << endl;
  cout << "Part 2: " << part2() << endl;

  return 0;
}
