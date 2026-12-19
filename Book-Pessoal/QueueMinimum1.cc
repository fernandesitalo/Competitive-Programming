#include <bits/stdc++.h>
using namespace std;

// precisamos saber quem e o elemento que sera removido nesta implementacao

deque<int> q;

// a fila vai "correr" somente em um sentido... da (esq p/ dir) ou (dir p/ esq)

int getMinimum(){
	return q.front();
}

// vamos deixar na fila somente quem nos interessa, i.e, somente os menores elementos
void insere(int element){
	while(!q.empty() && q.back() > element) q.pop_back(); // enquanto o final da fila for maior que o elemento atual, vamos fazer pop
	q.push_back(element);
}

// preciso saber quem eh o elemnto para remove-lo
void remove(int element){
	if(!q.empty() && q.front() == element) q.pop_front(); // na fila so vao ter os menores, entao vamos tirar um elemento somente se ele for o menor 
}



int main(){
	
	return 0;
}
