#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9


// intersecçao linha segmento


struct ponto{
  int x,y;
  ponto(){}
  ponto(int x, int y):x(x),y(y){}
  bool operator < (ponto p) const{
    if(x == p.x) return y < p.y;
    return x < p.x;
  }
};

// 1 px py 1 px
//   ax ay 1
// 1 bx by 1 bx

int det_ori(ponto p, ponto a, ponto b){
  int det = ((-(p.x*b.y) - (b.x*a.y) -(a.x*p.y)) + (p.y*b.x) + (a.y*p.x) + (b.y*a.x));
  return (det == 0 ? 0 : det > 0 ? 1 : - 1);
}
struct linha{
  double a,b,c;
};

void FazLinha(ponto p1,ponto p2, linha &l){ // dado 2 pontos controi uma linha
  if(fabs(p1.x - p2.x) < EPS){
    l.a = 1.0; l.b = 0.0;  l.c = -p1.x;
  }else {
    l.a = -(double) (p1.y-p2.y)/(p1.x-p2.x);
    l.b = 1.0;
    l.c = -(double)(l.a*p1.x) - p1.y;
  }
}

bool Paralelas(linha l1,linha l2){  //  l1//l2 ?
  return (fabs(l1.a-l2.a) < EPS) && fabs(l1.b-l2.b) < EPS;
}

bool Iguais(linha l1, linha l2){ //      l1 == l2 ?
  return Paralelas(l1,l2) && (fabs(l1.c-l2.c) < EPS);
}

bool Intersecao(linha l1,linha l2,ponto &p){ //   l1 intercepta l2 ?
  if(Paralelas(l1,l2)) return false;
  p.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);
  if(fabs(l1.b) > EPS) p.y = -(l1.a * p.x + l1.c);
  else                 p.y = -(l2.a * p.x + l2.c);
  return true;
}


// segmento a--b linha r--s
bool segmentoIntersecaoLinha(ponto a,ponto b, ponto r, ponto s){

  if(b.x > 0 && a.x > 0) return true;
  if(b.x < 0 && a.x < 0) return true;

  int A = det_ori(r,a,b);
  int E = det_ori(s,a,b);

  if(A == 0 || E == 0) return false;

  return (A != E);
}

struct parede{
  int y1,y2;
  parede(int y1,int y2): y1(y1),y2(y2){}
  bool operator < (parede b) const {
    return y1 < b.y1;
  }
};
vector<parede> P; // P-> paredes



bool operator < (int x, parede b){ // upper_bound
  return P[x] < b;
}

#define vai freopen("in","r",stdin);

int main(){

  // vai
  int t;
  cin>>t;
  linha par,aux;
  FazLinha(ponto(0,0),ponto(0,100),par);

  while(t--){
    ponto E;

    cin>>E.x>>E.y;
    int p;
    cin>>p;
    P.clear();
    for(int i = 0 ; i < p ; ++i){
      int y1,y2;
      cin>>y1>>y2;
      P.push_back(parede(min(y1,y2),max(y2,y1)));
    }

    sort(P.begin(),P.end());

    int g;
    cin>>g;
    int ans = 0;
    for(int i = 0 ; i < g ; ++i){
      ponto R;
      cin>>R.x>>R.y;

      FazLinha(E,R,aux);

      ponto pt;
      Intersecao(par,aux,pt);

      int ini = (int) (lower_bound(P.begin(),P.end(),parede(pt.y,pt.y)) - P.begin());
      int fim = (int) (upper_bound(P.begin(),P.end(),parede(pt.y,pt.y)) - P.begin());


      bool da = true;
      for(int j = max(0,ini-3) ; j < min(fim+3,p) && da ; ++j){
        if(segmentoIntersecaoLinha(E,R,ponto(0,P[j].y1),ponto(0,P[j].y2))){
          da = false;
        }
      }
      if(da){
        ans++;
      }

    }
    cout << g - ans << '\n';
  }
  return 0;
}
