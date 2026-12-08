#include <bits/stdc++.h>
#include <variant>
using namespace std;
using i64 = long long;

struct Diff {
  int dx;
  int dy;
};

using Point = pair<int, int>;
using Between = pair<string, string>;
using Delta = pair<Diff, string>;
using Info = variant<Point, Between, Delta>;

using inp_t = map<string, vector<Info>>;

Point calc(string s, inp_t& mp) {
  auto it = mp.find(s);
  if (it == mp.end()) {
    cerr << "Missing key in map: [" << s << "]\n";
    exit(1);
  }

  auto info = mp.at(s);

  if (const auto* pt = get_if<Point>(&info)) {
    return *pt;
  } else if (const auto* btw = get_if<Between>(&info)) {
    Point p1 = calc(btw->first, mp);
    Point p2 = calc(btw->second, mp);
    return {(p1.first + p2.first) / 2, (p1.second + p2.second) / 2};
  } else {
    const auto& d = get<Delta>(info);
    Point base = calc(d.second, mp);
    return {base.first + d.first.dx, base.second + d.first.dy};
  }
}

i64 part1(inp_t inp) {
  i64 ans = 0;

  Point coords = calc("SHOVEL", inp);
  cout << coords.first << " " << coords.second << endl;

  return ans;
}

i64 part2(inp_t inp) {
  i64 ans = 0;
  Point coords = calc("X", inp);
  cout << coords.first << " " << coords.second << endl;
  return ans;
}

pair<string, string> split_comma(string str) {
  auto pos = str.find(',');
  return { string(str.substr(0, pos)), string(str.substr(pos + 1)) };
}

inp_t input() {
  string line;
  map<string, Info> mp;
  while (getline(cin, line)) {
    stringstream ss(line);
    string s;
    vector<string> toks;
    while (getline(ss, s, ' ')) {
      toks.push_back(s);
    }

    string cur = toks[0];
    Info info;
    if (toks[2] == "at") {
      auto [a, b] = split_comma(toks[3]);
      info = Point(stoi(a), stoi(b));
    } else if (toks[2] == "between") {
      info = Between(toks[3], toks[5]);
    } else {
      auto [a, b] = split_comma(toks[2]);
      info = Delta(
        {
          {.dx = stoi(a), .dy = stoi(b)},
          toks[4]
        }
      );
    }
    mp[cur] = info;
  }
  return mp;
}

int main() {
  inp_t inp = input();

  cout << "Part 1: " << part1(inp) << endl;
  cout << "Part 2: " << part2(inp) << endl;

  return 0;
}
