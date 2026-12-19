#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;

int L_id[maxn];
int P[maxn]; // P -> anterior

int vet[maxn];
int main(){

  int n;
  cin>>n;
  for(int i = 0 ; i < n ; ++I){
    cin>>vet[i];
  }

  // Lis nlgn
  int lis_end = 0;
  vector<int> L;
  for(int i = 0 ; i < n ; ++i){
    int pos = lower_bound(L.begin(),L.end(),vet[i]) - L.begin();
    if(pos == (int)L.size()){
      L.push_back(vet[i]);
      lis_end = i;
    }else{
      L[pos] = vet[i];
    }

    // o lis ate a posição pos esta correto ate o momento
    // entao o lis, na posicao 'pos', tem o valor do vetor na posicao 'i' - atual
    L_id[pos] = i;

    // se esse cara esta no Lis, o anterior a ele é L_id[pos-1]
    // tipo um vetor de pai
    P[i] = pos == 0 ? -1 : L_id[pos-1];
  }

  // L.size() é o tamanho do Lis do array
  // reconstrução , começa do ultimo cara que tenho ctz que esta no lis --- lis_end
  vector<int> rec;
  int x = lis_end;
  for( ; P[x] >= 0 ; x = P[x]){
    rec.push_back(vet[x]);
  }
  rec.push_back(vet[x]);
  reverse(rec.begin(),rec.end());

  // em rec temos a recontrução do vetor
  for(auto rec : i)cout << i <<'\n';
}
