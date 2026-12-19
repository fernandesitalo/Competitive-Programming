/*	
 busca se o ponto esta dentro do poligono en NlgN 
 a borda do poligono e considerada fora
*/
#include "bits/stdc++.h"
using namespace std;
typedef long long ll;

int const maxn = 1e5+100;

struct pt{
	ll x,y;
	pt(){}
	pt(ll x,ll y) : x(x),y(y){}
} P[maxn];

#define EPS 0

inline int cmp(long double x,long double y = 0){ return (x <= y + EPS) ? (x+EPS < y) ? -1 : 0 : 1; }
bool in_box(pt a, pt b, pt c){
    return ( cmp(c.x, min(a.x, b.x)) >= 0 && cmp(c.x, max(a.x, b.x)) <= 0
        &&   cmp(c.y, min(a.y, b.y)) >= 0 && cmp(c.y, max(a.y, b.y)) <= 0 );
}

inline int orientacao(pt p, pt a, pt b){
  ll det = ((-(p.x*b.y) - (b.x*a.y) -(a.x*p.y)) + (p.y*b.x) + (a.y*p.x) + (b.y*a.x));
  return det == 0 ? 0 : det > 0 ? 1 : -1 ;
}
inline bool insideTriangle(pt p,pt a, pt b, pt c){ // funcao boa
	if(orientacao(b,a,p)!= orientacao(c,a,p) && orientacao(a,c,p) != orientacao(b,c,p)) return true;
	if(orientacao(a,b,p) == 0) return in_box(a,b,p);
	if(orientacao(a,c,p) == 0) return in_box(a,c,p);
	if(orientacao(b,c,p) == 0) return in_box(b,c,p);
	return false;
}

int main(){
	int n; 
  scanf("%d",&n);
  for(int i = 0 ; i < n ; ++i){
    scanf("%lld%lld",&P[i].x,&P[i].y); // polygono sentido horario
  }

  int m; cin>>m;
  pt p;
  for(int i = 0 ; i < m; ++i){
    scanf("%lld%lld",&p.x,&p.y); // pontos query

    int l = 1, r = n-1;
    while(r > l){
      int m = (l+r)/2;
      int D = orientacao(p,P[0],P[m]);
      if(D < 0) l = m+1; // direita de m
      else r = m; // esquerda de m
    }
    int cnt = 0;

    if(orientacao(p,P[0],P[n-1]) != 0 && orientacao(p,P[0],P[1]) != 0){
      // se esta totalmente dentro do triangulo formado por (0,r,r+1)  e (0,r,r-1) e nao esta nas bordas (r+1,r) e (r-1,r)
      if(n > r+1 && insideTriangle(p,P[0],P[r],P[r+1]) && orientacao(p,P[r],P[r+1]) != 0) cnt++;
      if(r-1 > 0 && insideTriangle(p,P[0],P[r],P[r-1]) && orientacao(p,P[r],P[r-1]) != 0) cnt++;
    }
	
    if(cnt == 0) { // o ponto esta fora do poligono
			return !printf("NO\n");
    }
  }
  return !printf("YES\n");
}
