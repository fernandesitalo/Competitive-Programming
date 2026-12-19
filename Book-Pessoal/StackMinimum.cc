#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii; // <element,minimum_element>

stack<ii> s;

// elemento minimo eh atualizado toda vez antes de inserir no topo
// top().second vai ser o menor absoluto da pilha atual
int get_minimum(){
	return s.top().second;
}

// atualiza o minimo absoluto da pilha com o elemento x, e insere o novo elemento {elemento,minimo_absoluto}
void insere(int x){
	int minimum = min(x, s.empty()?x:s.top().second);
	s.push({x,minimum});
}

// remove da pilha
void remove(){
	s.pop();
}

int main(){
	
	return 0;
}
