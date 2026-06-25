#include <assert.h>
#include <vector>

using namespace std;

vector<int> operator+(vector<int> a, const vector<int> &b) {
  a.reserve(a.size() + b.size());
  a.insert(a.end(), b.begin(), b.end());
  return a;
}

int main(int argc, const char **argv) {
  vector<int> a{0, 1, 2};
  vector<int> b{1, 2, 3};
  vector<int> c = a + b;
  assert(c == vector<int>({0, 1, 2, 1, 2, 3}));
  assert(a == vector<int>({0, 1, 2}));
  vector<int> d = std::move(a) + b;
  assert(d == vector<int>({0, 1, 2, 1, 2, 3}));
  assert(a.empty());
  return 0;
}
