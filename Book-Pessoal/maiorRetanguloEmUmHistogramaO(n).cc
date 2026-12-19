#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int const maxn = 1e5+100;
int n;
ll hist[maxn];

ll MaxRetanguloHistograma(){
  vector<int> s;
  ll maxArea = 0;
  int i = 0;

  while(n > i || !s.empty() ){

    // enquanto for crescente coloca na pilha
    if(n > i && (s.empty() || hist[i] >= hist[s.back()])){
      s.push_back(i++);
    }
    else{

      int j = s.back(); // como e crescente, todos dessa posicao (j) ate i-1 tem pelo menos altura hist[j]
      s.pop_back();

      // pega retangulo valido

      if(s.empty())
        maxArea = max(maxArea,i*hist[j]);
      else
        maxArea = max(maxArea, ( i - s.back() - 1 )  * hist[j]);
    }
  }
  return maxArea;
}


int main(){

  while(scanf("%d",&n) && n){
    for(int i = 0 ; i < n ; ++i) scanf("%lld",hist+i);
    printf("%lld\n",MaxRetanguloHistograma());
  }

  return 0;
}
