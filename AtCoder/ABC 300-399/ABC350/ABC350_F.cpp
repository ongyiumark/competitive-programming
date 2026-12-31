/* https://atcoder.jp/contests/abc350/tasks/abc350_f */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  string s; cin >> s;
  int n = s.size();
  
  
  int level = 0, max_level = 0;
  for (int i = 0; i < n; i++) {
    if (s[i] == '(') level++;
    if (s[i] == ')') level--;
    max_level = max(max_level, level);
  }

  vector<vector<pair<char,int>>> words;
  vector<vector<char>> word_stack(max_level+1);
  vector<vector<int>> ref_stack(max_level+1);

  for (int i = 0; i < n; i++) {
    if (s[i] == '(') level++;
    else if (s[i] == ')') {
      if (level & 1) {
        for (char &ch : word_stack[level]) {
          if (ch == '?') continue;
          ch ^= 32;
        }
        ranges::reverse(word_stack[level]);
        ranges::reverse(ref_stack[level]);
      }

      vector<pair<char,int>> curr_word;
      for (int j = 0; j < (int)word_stack[level].size(); j++) {
        curr_word.emplace_back(word_stack[level][j], ref_stack[level][j]);
      }
      word_stack[level].clear();
      ref_stack[level].clear();
      level--;
      word_stack[level].push_back('?');
      ref_stack[level].push_back(words.size());
      words.push_back(curr_word);
    }
    else {
      word_stack[level].push_back(s[i]);
      ref_stack[level].push_back(-1);
    }
  }
  vector<pair<char,int>> curr_word;
  for (int j = 0; j < (int)word_stack[0].size(); j++) {
    curr_word.emplace_back(word_stack[0][j], ref_stack[0][j]);
  }
  words.push_back(curr_word);

  int m = words.size();
  auto print_word = [&](this auto&& self, int idx) -> void {
    auto &curr_word = words[idx];
    for (int j = 0; j < (int)curr_word.size(); j++) {
      if (curr_word[j].second == -1) cout << curr_word[j].first;
      else self(curr_word[j].second);
    }
  };
  print_word(m-1);
  cout << "\n";

  return 0;
}
