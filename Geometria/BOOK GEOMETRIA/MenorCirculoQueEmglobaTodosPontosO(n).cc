/*
	Menor circulo que engloba um conjunto de pontos
	complexidade O(n)
*/
#include <bits/stdc++.h>
using namespace std;
int const maxn = 1e5;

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

  circle () : r(-1.0) {}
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


circle cover(int np, int nb = 0){ // numero de pontos
  if (nb == 3) return circle(b[0], b[1], b[2]); // tres pontos que ficaram de fora

  if (np < 0) return nb == 0 ? circle() : nb == 1 ? circle(b[0]) : circle(b[0], b[1]);

  circle c = cover(np - 1, nb); // menor circulo sem esse ponto
  lf dist = hypot(p[np].x - c.x, p[np].y - c.y);
  // se esse ponto esta dentro do circulo, deu bom
  if (dist <= c.r) return c; 
  // se não ele e externo e deve pertencer a borda
  b[nb] = p[np];
  return cover(np - 1, nb + 1);
}


int main(){
	cin.sync_with_stdio(0),cin.tie(0);
	srand(time(0));
	int n;// n pontos, 0 ate n-1
	random_shuffle(p,p+n);
	circle c = cover(n-1,0);
	return 0;
}
