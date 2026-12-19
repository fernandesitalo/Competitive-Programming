#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;

int st[maxn*4],vet[maxn],n;

#define inf 0x3f3f3f3f

#define L (no*2)
#define R (L+1)
#define M ((l+r)/2)
int neutro = inf;

int comp(int a, int b){
  return min(a,b);
}

void build(int no, int l, int r){
  if(l == r){
    st[no] = vet[l];
  }else{
    build(L,l,M);
    build(R,M+1,r);
    st[no] = comp(st[L],st[R]);
  }
}

int query(int no, int l, int r, int posl, int posr){
  if(l > posr || posl > r)  return neutro;
  if(l >= posl && r <= posr) return st[no];

  return comp( query(L,l,M,posl,posr) ,  query(R,M+1,r,posl,posr) );
}

void update(int no, int l, int r, int pos, int value){
  if(l == r && l == pos){
    st[no] = value;
  }
  else if(pos >= l && pos <= r){
    update(L,l,M,pos,value);
    update(R,M+1,r,pos,value);
    st[no] = comp( st[L] , st[R] );
  }
}

int main(){
  return 0;
}
