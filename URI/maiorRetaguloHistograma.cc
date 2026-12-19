typedef long long ll;
ll barra[maxn];
ll MaiorRetanguloHistograma(int n){ // tam do histograma
  //  para cada barra 'x' calculamos o maior retangulo
  // considerando ela como a menor barra
  //  precisamos do indice da barra menor que x a esquerda
  //  precisamos do indice da barra menor que x a direita

  int i = 0;
  ll ans = 0;
  stack<ll> p;

  while(!p.empty() || n > i){

    if(n > i && (p.empty() || barra[i] >= barra[p.top()])) p.push(i++);
    else{
      // todas barras depois de p.top() ate i-1 é maior que ela!

      // barra 'i' e a menor barra a direita de x
      // barra 'p.top()' e x
      // barra 'p.top()-1' e a menor barra a esquerda de x
      ll menorbarra = p.top(); p.pop();
      ll largura = p.empty()? (i) : (i-p.top()-1);
      ans = max(ans,  barra[menorbarra] * largura);
    }
  }
  return ans;
}


