#include <bits/stdc++.h>
using namespace std;

#define inf 0x3f3f3f3f3f3f3f3f
int const maxn = 1e5+100;
typedef long long ll;
typedef pair<ll,int> ii;

int n; // quantidade de barras
ll bar[maxn]; // valores das barras
ii st[maxn*4]; //  <valordabarra,posicaodabarra>

#define L(x_)(x_<<1)
#define R(x_)((x_<<1)+1)

// build normal da segmente tree
void build(int no, int l, int r){
  if(l == r){
    st[no] = ii(bar[l],l);
  }else{
    int middle = (l+r)/2;
    build(L(no),l,middle);
    build(R(no),middle+1,r);
    st[no] = min(st[L(no)],st[R(no)]);
  }
}

// RQM normal da segment tree, porem que retorna a posicao do menor elemento
ii RQM(int no,int l,int r,int posl, int posr){
  if(l > posr || posl > r) return ii(inf,0); // neutro
  if(l >= posl && r <= posr) return st[no];
  int middle = (l+r)/2;
  return min(RQM( L(no) ,l,middle,posl,posr),RQM( R(no) ,middle+1,r,posl,posr));
};


// principal a ser reentendido e esta funcao
ll MaiorRetanguloHistograma(int l, int r){
  if(l > r) return -inf;
  if(l == r)  return bar[l];

  int m = RQM(1,0,n-1,l,r).second; // posicao da menor barra entre l e r

  // considerar o todo intervalor
  // considerar a esquerda de m
  // considerar a diretira de m
  return max((r-l+1)*bar[m], // todo intervalo
  max( MaiorRetanguloHistograma(l,m-1), MaiorRetanguloHistograma(m+1,r)) // direita e esquerda de m
  );
}

int main(){
  // freopen("in","r",stdin);

  while(scanf("%d",&n) && n){
    for(int i = 0 ; i < n ; ++i)  scanf("%lld",bar+i);
    build(1,0,n-1);
    printf("%lld\n",MaiorRetanguloHistograma(0,n-1));
  }
  return 0;
}
