#include <bits/stdc++.h>
using namespace std;


int const maxn = 41;


typedef long double lf;
struct pt { lf x, y;
  pt(){}
  pt(lf x, lf y) : x(x),y(y){}
}  p[maxn], b[3];


// retorna distância^2 de p até (0,0)
lf norma(pt p) { return p.x * p.x + p.y * p.y; }

lf dist(pt a, pt b){
  return hypot(a.x-b.x,a.y-b.y);
}

struct circle{
  lf x, y, r;

  circle () : r(0.0) {}
  circle (pt a) : x(a.x), y(a.y), r(0.0) {}
  circle (pt a, pt b){
    x = (a.x + b.x) / 2.0;
    y = (a.y + b.y) / 2.0;
    r = hypot(x - a.x, y - a.y);
  }


  // dado 3 pontos faz um circulo
  circle (pt a, pt b, pt c) : r(-1.0)
  {
    lf d = 2 * ((a.x - b.x) * (b.y - c.y) - (a.y - b.y) * (b.x - c.x));
    if (d){
      lf ab = norma(a) - norma(b);
      lf bc = norma(b) - norma(c);

      x =  lf(ab * (b.y - c.y) - bc * (a.y - b.y)) / d;
      y = -lf(ab * (b.x - c.x) - bc * (a.x - b.x)) / d;
      r = hypot(x - a.x, y - a.y);
    }
  }

};

#define EPS 1e-15

circle cover(int np, int nb){
  if (nb == 3) return circle(b[0], b[1], b[2]);

  if (np < 0) return nb == 0 ? circle() : nb == 1 ? circle(b[0]) : circle(b[0], b[1]);

  circle c = cover(np - 1, nb);
  lf dist = hypot(p[np].x - c.x, p[np].y - c.y);
  if ((c.r - dist) >= EPS ) return c;

  b[nb] = p[np];
  return cover(np - 1, nb + 1);
}




#define inf 0x3f3f3f3f3f3f3fl

int main(){


  freopen("in","r",stdin);


  srand(time(NULL));

  int n;

  cout << setprecision(2) << fixed;

  while(cin>>n && n){

    pt casa[n+2];

    for(int i = 0 ; i < n; ++i ) cin>>casa[i].x>>casa[i].y;

    if(n == 1){
      cout <<  0.00 << endl;
      continue;
    }
    if(n == 3){
      cout << min(dist(casa[0],casa[1]),min(dist(casa[0],casa[2]),dist(casa[1],casa[2])))/2. << endl;
      continue;
    }

    random_shuffle(casa,casa+n);

    lf ans = inf;

    // #define EPS 1e-15
    int cnt = 0;
    pt centro;
    for(int i = 0 ; i < n ; ++i){
      for(int j = i+1 ; j < n ;++j){

        cnt = 0;

        circle a1(casa[i],casa[j]);
        centro = pt(a1.x,a1.y);

        for(int u = 0 ; u < n ; ++u){
          lf d = dist(casa[u],centro);
          if(d > a1.r || fabs (d - a1.r) > EPS){
            p[cnt++] = casa[u];
          }
        }

        circle a2 = cover(cnt-1,0);

        ans = min(ans,max(a1.r,a2.r));

        for(int k = j+1 ; k < n ; ++k){

          circle a(casa[i],casa[j],casa[k]);
          centro = pt(a.x,a.y);

          cnt = 0;

          for(int e = 0 ; e < n ; ++e){
            lf d = dist(casa[e],centro);
            if(d > a.r || fabs (d - a.r) > EPS){
              p[cnt++] = casa[e];
            }
          }

          circle b = cover(cnt-1,0);

          ans = min(ans,max(b.r,a.r));

        }
      }
    }
    cout << ans << endl;

  }

  return 0;
}
