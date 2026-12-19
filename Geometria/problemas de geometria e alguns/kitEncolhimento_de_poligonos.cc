/*
	kit de encolhimento de poligonos... 
	dado um poligono convexo e dois pontos A e B, quero encolher o poligono
	posso selecionar o ponto medio entre o vertice e A e o vertice e B
	o poligono resultante deve ser convexo e de menor area
	
	fazer uma pd <idx, op1 , op2>
	vertice atual que estou considerando e quais são os dois ultimos pontos
	isto é, quais opcoes escolhi, qual ponto medio peguei...
	
	fazendo isso e verificando se o poligono formado é convexo ...
	quando se chega ao ultimo ponto deve verificar se ele fecha
	a convexidade com os primeiros pontos estabelecidos
	
	permutar os dois primeiros pontos entre os pontos medios e rodar a pd...
	tenta com sinal > 0 e sinal < 0
*/
#include <bits/stdc++.h>
using namespace std;
int const maxn = 1e5+100;
typedef long double lf;

#define INF 1e50
lf x[maxn],y[maxn];
lf pd[2][2][maxn];
int N;
int vis[2][2][maxn],VIS;

struct pt{
  lf x,y;
  pt(){}
  pt(lf x, lf y) : x(x), y(y){}
} P[maxn];

inline lf cross(pt a, pt b, pt p){ 
	return (a.y*p.x)+(a.x*b.y)+(b.x*p.y)-(a.x*p.y)-(b.y*p.x)-(a.y*b.x); 
}

inline lf AREA(pt a,pt b,pt c){
  return fabs(cross(a,b,c)/2.);
}

pt P0,A,B,P1;

inline pt getop(pt a, int op){
  if(op == 0) 
		return pt((a.x+A.x)/2.,(a.y+A.y)/2);
  return pt((a.x+B.x)/2.,(a.y+B.y)/2);
}

// checa se continua convexo...
inline bool check(pt a,pt b,pt c,int sinal){ 
  lf d = cross(a,b,c);
  if(d >= 0 && sinal > 0) return true;
  if(d <= 0 && sinal < 0) return true;
  return false;
}


lf F(int op1,int op2,int idx,int sinal){

  if(idx == N){
    pt p1 = getop(P[idx-2],op1);
    pt p2 = getop(P[idx-1],op2);
    if( check(p1,p2,P0,sinal) && check(p2,P0,P1,sinal)) return 0;
    return INF;
  }

  if(vis[op1][op2][idx] == VIS) return pd[op1][op2][idx];
  vis[op1][op2][idx] = VIS;

  lf &ref = pd[op1][op2][idx];

  ref = INF;

  pt p1 = getop(P[idx-2],op1);
  pt p2 = getop(P[idx-1],op2);

  if(check(p1,p2,getop(P[idx],0),sinal))
    ref = F(op2,0,idx+1,sinal) + AREA(P0,p2,getop(P[idx],0));

  if(check(p1,p2,getop(P[idx],1),sinal))
    ref = min(ref,F(op2,1,idx+1,sinal) + AREA(P0,p2,getop(P[idx],1)));

  return ref;
}

int main(){

  // freopen("in","r",stdin);
  // cin.sync_with_stdio(0),cin.tie(0);
  
  scanf(" %d",&N);
  for(int i = 0 ; i < N; ++i){
    scanf("%Lf%Lf",&P[i].x,&P[i].y);
  }
  scanf("%Lf%Lf",&A.x,&A.y);
  scanf("%Lf%Lf",&B.x,&B.y);

  lf ans = INF,temp;
  VIS = 1;
  for(int i = 0 ; i < 2 ; ++i){
    for(int j = 0 ; j < 2 ; ++j){
      P0 = getop(P[0],i);
      P1 = getop(P[1],j);
      VIS++;
      temp = F(i,j,2,1);
      if(temp > 0) ans = min(temp,ans);
      VIS++;
      temp = F(i,j,2,-1);
      if(temp > 0) ans = min(temp,ans);
    }
  }
  printf("%.3Lf\n",ans);
  return 0;
}
