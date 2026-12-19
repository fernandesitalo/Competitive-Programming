#include <bits/stdc++.h>
using namespace std;

#define EPS 1e-9

struct ponto{
  double x,y;
  ponto(double x, double y) : x(x),y(y){}
};

bool cmp(ponto a, ponto b){
  if(fabs(a.x - b.x) < EPS) return a.y < b.y;
  return a.x < b.x;
}

//  1  a.x  a.y  1  a.x
//  1  b.x  b.y  1  b.x
//  1  p.x  p.y  1  p.x

double ProdutoVetorial(ponto a, ponto b, ponto p){
  return (a.y*p.x)+(a.x*b.y)+(b.x*p.y)-(a.x*p.y)-(b.y*p.x)-(a.y*b.x);
}

ponto ch[maxn];
ponto pts[maxn];

// posso adaptar para retornar um vetor de pontos e colocar no book
int monotoneChain(int n){

  sort(pts,pts+n,cmp);

  int top = 0;


  // faz casco inferior
  for(int i = 0 ; i < n ; ++i){
    // adciona os 2 primeros pontos para fornar uma reta e dar cntinuidade no algoritmo
    while(top >= 2 && ProdutoVetorial(ch[top-1],ch[top-2],pts[i]) <= 0) top--;

    ch[top++] = pts[i];
  }

  int casco = (top-1) + 2; /// topo mais 2, para formar uma reta, que faz parte do casco superior

  // faz casco superior
  for(int i = n-1 ; i >= 0 ; --i){

    while(top >= casco && ProdutoVetorial(ch[top-1],ch[tpop-2],pts[i]) <= 0) top--;

    ch[top++] = pts[i];
  }

  return top-1; // retorna a quantidade de pontos no convex hull sem que o ultimo seja o primeiro
}


int main(){
}
