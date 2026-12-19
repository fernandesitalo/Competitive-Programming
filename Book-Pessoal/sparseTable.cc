#include <bits/stdc++.h>
using namespace std;


/*
  Sparse Table
    responde em O(1) consultas do tipo RMQ
    SÓ EH POSSIVEL CONSULTAS QUE PODEM SE SOBREPOR : exemplo : min(min(a,b)c)
    nao suporta update

  Aplicacao :
    valor minimo/maximo entre L e R

  Contrucao : O(NlogN)

  precalculo de todos vetores com tamanho 2^i, onde i varia de 0 a lgmaxn

  exemplo  : vet [] = 5 , 2 , 4 , 7 , 6 , 3 , 1 , 2

  2^0 ---------- | 5 , 2 , 4 , 7 , 6 , 3 , 1 , 2 | 
  2^1 ---------- | 2 , 2 , 4 , 6 , 3 , 1 , 1 , - |	- menor da posicao (i) ate a poiscao (i+2^1)
  2^2 ---------- | 2 , 2 , 3 , 1 , 1 , - , - , - |
  2^3 ---------- | 1 , - , - , - , - , - , - , - |



*/

int const maxn = 1e5+100;
int const lgmaxn = lg2(maxn);

// VERY IMPORTANTE
// st[i][j] -> vai ter o Minimo da posicao (i) ate (i + 2^j)
//
//

int st[maxn][lgmaxn], vet[maxn];
int N;


void buildSparceTable(){
  for(int i = 0 ; i < N ; ++i) st[i][0] = vet[i];

  // podemos enchergar como arvore binaria implicita

  for(int j = 1 ; j < lgmaxn ; ++j){ // j ->  tamanho intervalo : 2,4,8,16,32...
    for(int i = 0 ; i + (1<<j) <= N ; ++i){ // i -> indice do elemento
      st[i][j] = min(st[i][j-1], st[i+(1<<(j-1))][j-1] );
      // minimo de i ate 2^j :: MIN( (i ate i+(2^j-1)) , (i+(2^j-1) ate i+(2^j-1)+(2^j-1)) )
	
	  // minimo de i ate i+2^j = min( minimo de i ate 2^(j-1) , minimo de i+(2^j-1) ate i+(2^j-1)+(2^j-1)) 
    }
  }
}


int queryRMQ(int l,int r){ // 0-index
 // int j = log2(r-l+1); // log2 do intervalo // DAH TL
  
  int j = 31 - __builtin_clz(r-l+1); 
	// caso long long ..... j = 63 -  __builtin_clz(r-l+1); 
	
  // MIN(parte esquerda, parte direita) pode ter interseccao ou nao
  return min(st[l][j],st[r-(1<<j) + 1][j]);
  
  // (l)-------------------------(r)
  //  XXXXXXXXXXXXXXX				---> st[l][j]
  //              XXXXXXXXXXXXXXXXX ---> st[r-(1<<j)+1][j]      
}

