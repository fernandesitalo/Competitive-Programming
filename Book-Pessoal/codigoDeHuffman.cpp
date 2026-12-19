#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
int const maxn = 1e3;

#define frequencia first
#define simbolo second
#define sz(T_) (int)T_.size()


set<ii> L;
void constroiLista(string frase){
  int fr[300];
  memset(fr,0,sizeof fr); // zera vetor de frequencia

  for(auto c : frase) fr[(int)c]++;

  for(int i = 0 ; i < 300 ; ++i){
    if(fr[i] > 0) L.insert({fr[i],i});
  }
}

vector<ii> Arvore[maxn];
map<int,int> mp; // cada node tem um identificador (simbolo ou um numero)
int cnt = 300 , att = 1 , root , conteudo[maxn];

int get_id(int simbolo){
  conteudo[att] = simbolo;
  if(mp.count(simbolo)) return mp[simbolo];
  return mp[simbolo] = att++;
}

void constroiArvore(){
  int nodeA,nodeB,nodeC;
  while(sz(L) > 1){
    ii A = *L.begin();
    L.erase(L.begin());
    ii B = *L.begin();
    L.erase(L.begin());

    nodeA = get_id(A.simbolo); // indice do simbolo
    nodeB = get_id(B.simbolo);

    // faz uniao dos nodes
    ii C(A.frequencia+B.frequencia , cnt++); // cnt comeca com 300 (mais que os simbolos ja existentes)
    nodeC = get_id(C.simbolo);

    // coloca na arvore
    Arvore[nodeC].push_back({nodeA,1});
    Arvore[nodeC].push_back({nodeB,0}); // a probabilidade maior recebe bit zero

    if(sz(L) == 0) root = nodeC;
    L.insert(C);
  }
}

map<int,string> CodigoHuffman;
void dfs(int u,string bits){
  if(sz(Arvore[u]) == 0){
    CodigoHuffman[conteudo[u]] = bits;
  }
  for(auto v : Arvore[u]){
    string aux = bits + (v.second?"1":"0");
    dfs(v.first,aux);
  }
}

string Decodifica(string codigo){
  string msg;
  int idx = 0;

  while(sz(codigo) > idx){
    int u = root;
    while( sz(Arvore[u]) ){
      if(Arvore[u][0].second == (codigo[idx]-'0')) u = Arvore[u][0].first;
      else if(Arvore[u][1].second == (codigo[idx]-'0')) u = Arvore[u][1].first;
      idx++;
    }
    msg += conteudo[u];
  }
  return msg;
}

string codifica(string msg){
  string codigo;
  for(auto i : msg) codigo+= CodigoHuffman[i];
  return codigo;
}

int main(){

  string msg = "paralelepipedo";

  constroiLista(msg);
  constroiArvore();
  dfs(root,""); // identifica a sequencia de bits para cada caracter e guarda

  string codigo = codifica(msg);

  cout << sz(codigo) << " : " << codigo << '\n';
  cout << Decodifica(codigo) << '\n';

  return 0;
}
