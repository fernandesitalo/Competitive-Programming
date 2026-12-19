#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii; // <elemento, minimo_absoluto>
stack<ii> s1,s2;

// nesta implementacao guardamos todos elementos no range que a fila de minimo se extende
// usamos 2 pilhas para implementar uma fila, e dessa forma guardamos todos

int getMinimum(){
	// temos que verificar as duas pilhas, pois a pilha s1 pode estar vazia
	int minimum;
	if(s1.empty() || s2.empty())
		minimum = (s1.empty()? s2.top().second : s1.top().second);
	else 
		minimum = min(s1.top().second,s2.top().second);
	return minimum;
}

void insere(int element){
	// o topo de s1 sempre tera o ultimo elemento inserido
	int minimum = (s1.empty()? element : min(element,s1.top().second));
	s1.push({element,minimum});
}

void remove(){
	// se s2 vazia, entao passar todos elementos de s1 para s2... isso vai inverter a ordem, o top de s2 vai ser o ultimo elemento inserido...
	if(s2.empty()){
		while(!s1.empty()){ 
			int element = s1.top().first;
			s1.pop();
			int minimum = s2.empty()? element : min(element,s2.top().second); // guarda o minimo no topo de s2 para obter o minimo quando s1 estiver vazia.
			s2.push({element,minimum}); 
		}
	}
	//~ int elementoRemovido = s2.top().first;
	s2.pop();
}

int main(){
	
	return 0;
}
