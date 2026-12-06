#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using i64 = long long;

using inp_t = vector<vector<int>>;

int bfs(int start, inp_t& adj) {
  int n = adj.size();
  vector<bool> visited(n);
  queue<int> q;

  visited[start] = 1;
  q.push(start);
  vector<int> level(n, 0);

  while (!q.empty()) {
    int cur = q.front();
    q.pop();

    for (int x : adj[cur]) {
      if (!visited[x]) {
        visited[x] = 1;
        level[x] = level[cur] + 1;
        q.push(x);
      }
    }
  }
  return *max_element(level.begin(), level.end());
}

i64 part1(inp_t& adj) {
  int ans, mn = INT_MAX;
  for (int i = 1; i < adj.size(); i++) {
    if (adj[i].size() > 0) {
      int level = bfs(i, adj);
      if (level < mn) {
        ans = i;
        mn = level;
      }
    }
  }

  return ans;
}

int dist(int start, inp_t& adj) {
  int n = adj.size();
  vector<bool> visited(n);
  queue<int> q;

  visited[start] = 1;
  q.push(start);
  vector<int> level(n, 0);

  while (!q.empty()) {
    int cur = q.front();
    q.pop();

    for (int x : adj[cur]) {
      if (!visited[x]) {
        visited[x] = 1;
        level[x] = level[cur] + 1;
        if (x == 2026) return level[x];
        q.push(x);
      }
    }
  }
  return -1;
}

int manhattan(int x, int y, int a, int b) {
  return abs(x - a) + abs(y - b);
}

i64 part2(inp_t& adj) {
  i64 ans = 0;
  int a = dist(1, adj);
  int b = dist(2, adj);
  int c = dist(3, adj);

  for (int i = 1; i <= 2500; i++) {
    for (int j = 1; j <= 2500; j++) {
      int l1 = manhattan(i, j, 47, 30);
      int l2 = manhattan(i, j, 29, 59);
      int l3 = manhattan(i, j, 56, 35);
      if (l1 == a && l2 == b && l3 == c) {
        cout << i << " " << j << endl;
        return 0;
      }
    }
  }
  return ans;
}

inp_t input() {
  int INF = 2500;
  vector<vector<int>> adj(INF);
  string line;
  while (getline(cin, line)) {
    vector<int> ids;
    stringstream ss(line);
    string id;
    while (getline(ss, id, ','))
      ids.push_back(stoi(id));
    for (int i = 1; i < ids.size(); i++) {
      adj[ids[0]].push_back(ids[i]);
      adj[ids[i]].push_back(ids[0]);
    }
  }
  return adj;
}

int main() {
  inp_t inp = input();

  cout << "Part 1: " << part1(inp) << endl;
  cout << "Part 2: " << part2(inp) << endl;

  return 0;
}
