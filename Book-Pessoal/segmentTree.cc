// não foi testada

#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;
int st[maxn*4],vet[maxn],n;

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

void update(int no, int l, int r, int pos, int value){
  if(l == r && l == pos){
    st[no] = value;
  }else if(pos >= l && pos <= r){
    int middle = (l+r)>>1;
    update(L(no),l,middle,pos,value);
    update(R(no),middle+1,r,pos,value);
    st[no] = comp( st[L(no)] , st[R(no)] );
  }
}

int main(){
  return 0;
}
