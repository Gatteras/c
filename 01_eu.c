#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int iabs(int x) { return (x < 0) ? -x : x; }

int eu_mod(int x, int y) {
  int r;
  assert(y != 0);
  r = x % y;
  if (r < 0)
    r += iabs(y);
  return r;
}

long long gcd(long long x, long long y) {
  long long q;
  q = eu_mod(x, y);
  if (q == 0)
    return y;
  return gcd(y, q);
}

long long gcd_nr(long long x, long long y) {
  long long q;
  for (;;) {
    q = eu_mod(x, y);
    if (q == 0)
      return y;
    x = y; y = q;
  }
}

int main() {
  long long x = 0, y = 0, g, g_nr;
  long long res;
  
  res = scanf("%lld %lld", &x, &y);
  assert(res == 2);
  g = gcd(x, y); g_nr = gcd_nr(x, y);
  printf("%lld %lld\n", g, g_nr);
  return 0;
}