#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 op_oct(int n, int a, int b) {
  return stoll(format("{:o}", n));
}

i64 op_bksp(int n, int a, int b) {
  return n / 10;
}

i64 op_append(int n, int a, int b) {
  return n * 10 + a;
}

i64 op_transform(int n, int a, int b) {
  string s = to_string(n);
  replace(s.begin(), s.end(), a + '0', b + '0');
  return stoll(s);
}

i64 op_mul(int n, int a, int b) {
  return n * a;
}

i64 op_div(int n, int a, int b) {
  return n / a;
}

using fn = i64 (*)(int, int, int);
struct Btn {
  fn op;
  int a;
  int b;
};
using inp_type = vector<Btn>;

void gen(const vector<Btn>& items, int n, vector<Btn>& curr, vector<vector<Btn>>& res) {
  res.push_back(curr);
  if (curr.size() == n) return;

  for (const auto& item : items) {
    curr.push_back(item);
    gen(items, n, curr, res);
    curr.pop_back();
  }
}

i64 part1(inp_type btns) {
  vector<vector<Btn>> sels;
  vector<Btn> curr;
  map<int, bool> seen;
  gen(btns, 3, curr, sels);
  i64 ans = 0;
  for (const auto& comb : sels) {
    i64 cur = 0;
    for (const auto& btn : comb)
      cur = btn.op(cur, btn.a, btn.b);
    if (!seen[cur]) {
      ans += cur;
      seen[cur] = 1;
    }
  }

  return ans;
}

void dfs(Btn btn, map<i64, bool>& seen, i64 cur, vector<Btn>& btns) {
  seen[cur] = 1;
  for (const auto& nxt : btns) {
    i64 nxt_val = nxt.op(cur, nxt.a, nxt.b);
    if (nxt_val < 10000 && !seen[nxt_val]) {
      dfs(btn, seen, nxt_val, btns);
    }
  }
}

i64 part2(inp_type btns) {
  map<i64, bool> seen;
  dfs(btns[0], seen, 0LL, btns);
  i64 ans = 0;
  for (auto [k, v] : seen) {
    ans += k;
  }
  return ans;
}

inp_type input() {
  string s;
  getline(cin, s);
  stringstream ss(s);
  string token;
  vector<string> inp;
  while (ss >> token) {
    inp.push_back(token);
  }
  vector<Btn> btns;
  for (auto s : inp) {
    Btn btn;
    if (s.length() == 3) {
      int A = s[1] - '0';
      btn = {.op = op_append, .a = A };
    } else if (s[2] == '-') {
      int A = s[1] - '0';
      int B = s[4] - '0';
      btn = {.op = op_transform, .a = A, .b = B};
    } else if (s[1] == '*') {
      int A = s[2] - '0';
      btn = {.op = op_mul, .a = A};
    } else if (s[1] == '/') {
      int A = s[2] - '0';
      btn = {.op = op_div, .a = A};
    } else if (s == "[oct]") {
      btn = {.op = op_oct};
    } else if (s == "[bksp]") {
      btn = {.op = op_bksp};
    }
    btns.push_back(btn);
  }
  return btns;
}

int main() {
  inp_type inp = input();

  cout << "Part 1: " << part1(inp) << endl;
  cout << "Part 2: " << part2(inp) << endl;

  return 0;
}
