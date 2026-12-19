#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

struct ponto{
  int x,y;

  ponto(){}
  bool operator < (ponto p){
    if(x == p.x) return y < p.y;
    return x < p.x;
  }

};

double produtoVetorial(ponto p,ponto a, ponto b){
  return (double)((-(p.x*b.y) - (b.x*a.y) -(a.x*p.y)) + (p.y*b.x) + (a.y*p.x) + (b.y*a.x));
}

vector< vector<int> > permutacoes;
int foi[5];
void perm(vector<int> v){
  if(v.size() == 3){
    permutacoes.push_back(v);
    return;
  }
  for(int i = 0 ; i < 4 ; ++i){
    if(!foi[i]){
      foi[i] = true;
      v.push_back(i);
      perm(v);
      v.pop_back();
      foi[i] = false;
    }
  }
}

int det3pontos_ori(ponto p, ponto a, ponto b){
  double det = ((-(p.x*b.y) - (b.x*a.y) -(a.x*p.y)) + (p.y*b.x) + (a.y*p.x) + (b.y*a.x));
  return fabs(det) < EPS ? 0 : det > 0 ? 1 : -1 ;
}

bool dentroTriangulo2(ponto P,ponto A,ponto B,ponto C){
  double area = fabs(produtoVetorial(A,B,C))/2.0;

  double area1 = fabs(produtoVetorial(P,A,B))/2.0;
  double area2 = fabs(produtoVetorial(P,A,C))/2.0;
  double area3 = fabs(produtoVetorial(P,C,B))/2.0;

  return fabs(area - (area1+area2+area3)) < EPS;
}

// verifica se o ponto P esta dentro triangulo ABC
bool dentroTriangulo(ponto P,ponto A,ponto B,ponto C){

  int a = det3pontos_ori(P,A,B);
  int b = det3pontos_ori(P,A,C);
  int c = det3pontos_ori(P,B,C);

  // verifica se está entre 2 lados
  // verifica se esta entre outros 2 lados...
  // dessa garantimos que esta dentro do triangulo;;
  /// if((a!= b) && (b!= c)) -> considerando borda fora

  if((a!= b || !(a||b)) && (b!= c || !(b||c))){ // considerando borda dentro
    return true;
  }
  return false;
}


void corre(){
  cout << " O>\n";
  cout << "<| \n";
  cout << "/ >\n";
  exit(0);
}


void render(){
  cout << "\\O/\n";
  cout << " | \n";
  cout << "/ \\\n";
  exit(0);
}

int main(){
  memset(foi,0,sizeof foi);
  perm(vector<int>());

  vector<ponto> P(4);

  for(int i = 0 ; i < 4 ; ++i){
    cin>>P[i].x >> P[i].y;
  }
  ponto p; cin >> p.x >> p.y;

  if((produtoVetorial(P[0],P[1],P[2])==0) && (produtoVetorial(P[0],P[1],P[3])==0) && (produtoVetorial(P[0],P[2],P[3])==0) ){
    corre();
  }

  for(int i = 0 ; i < (int)permutacoes.size(); ++i){ // testar todos triangulos possiveis e verificar se o ponto não esta dentro deles

    int a = permutacoes[i][0];
    int b = permutacoes[i][1];
    int c = permutacoes[i][2];

    if(dentroTriangulo  (p,P[a],P[b],P[c])){
      render();
    }
  }
  corre();
  return 0;
}
