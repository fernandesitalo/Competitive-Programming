#include <bits/stdc++.h>
using namespace std;

#define maxn 100010

typedef long long ll;         // substituir por lf, caso os pontos não sejam inteiros
typedef long double lf;
struct point { ll x, y; }  p[maxn], b[3];

// retorna distância^2 de p até (0,0)
ll norma(point p) { return p.x * p.x + p.y * p.y; }

struct circle{
  lf x, y, r;

  circle () : r(-1.0) {}
  circle (point a) : x(a.x), y(a.y), r(0.0) {}
  circle (point a, point b){
    x = (a.x + b.x) / 2.0;
    y = (a.y + b.y) / 2.0;
    r = hypot(x - a.x, y - a.y);
  }
  circle (point a, point b, point c) : r(-1.0)
  {
    ll d = 2 * ((a.x - b.x) * (b.y - c.y) - (a.y - b.y) * (b.x - c.x));
    if (d){
      ll ab = norma(a) - norma(b);
      ll bc = norma(b) - norma(c);

      x =  lf(ab * (b.y - c.y) - bc * (a.y - b.y)) / d;
      y = -lf(ab * (b.x - c.x) - bc * (a.x - b.x)) / d;
      r = hypot(x - a.x, y - a.y);
    }
  }
};

circle cover(int np, int nb){
  if (nb == 3) return circle(b[0], b[1], b[2]);
  if (np < 0) return nb == 0 ? circle() : nb == 1 ? circle(b[0]) : circle(b[0], b[1]);

  circle c = cover(np - 1, nb);
  lf dist = hypot(p[np].x - c.x, p[np].y - c.y);
  if (dist <= c.r) return c;

  b[nb] = p[np];
  return cover(np - 1, nb + 1);
}

int main(){
  cin.sync_with_stdio(0), cin.tie(0);

  int n;
  cin >> n;
  for (int i = 0; i < n; ++i) cin >> p[i].x >> p[i].y;

  srand(19988991);
  random_shuffle(p, p + n);
  circle c = cover(n - 1, 0);

  cout << fixed << setprecision(20) << c.x << ' ' << c.y << '\n' << c.r << '\n';

  return 0;
}
