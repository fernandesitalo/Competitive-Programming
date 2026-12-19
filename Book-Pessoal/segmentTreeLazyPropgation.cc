//  não foi testada

#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;
int st[maxn*4],lazy[4*maxn],vet[maxn],n;

#define inf 0x3f3f3f3f
#define L(x_) (x_<<1)
#define R(x_) ((x_<<1)+1)

int neutro = inf;

int comp(int a, int b){
  return min(a,b);
}

void build(int no, int l, int r){
  if(l == r){
    st[no] = vet[l];
  }else{
    int middle = (l+r)>>1;// deslocado para esquerda
    build(L(no),l,middle);
    build(R(no),middle+1,r);
    st[no] = comp(st[L(no)],st[R(no)]);
  }
}

int query(int no, int l, int r, int posl, int posr){
  if(l > posr || posl > r)  return neutro;
  if(l >= posl && r <= posr) return st[no];
  int middle = (l+r)>>1;

  return comp( query(L(no),l,middle,posl,posr) ,  query(R(no),middle+1,r,posl,posr) );
}

void propaga(int no){ // propaga para os filhos / atualiza filhos
// caso RQM
  lazy[L(no)] += lazy[no];
  lazy[R(no)] += lazy[no];

  st[L(no)] += lazy[no];
  st[R(no)] += lazy[no];

  lazy[no] = 0;
}

void update(int no, int l, int r, int i, int j, int value){
  if(i > r || l > j) return; // totalmente fora

  if(l >= i && r <= j){ // interamente continudo

    // o pai esta atualizado, entao se houzer algo em lazy[no], devo atualizar os filhos...
    lazy[no] += value;
    st[no] += value; // caso RQM
    return;
  }

  if( lazy[no] ) propaga(no);

  int middle = (l+r)>>1;
  update(L(no),l,middle,i,j,value);
  update(R(no),middle+1,r,i,j,value);

  st[no] = comp( st[L(no)] , st[R(no)]);
}

int main(){
  return 0;
}
