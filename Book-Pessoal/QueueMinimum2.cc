#include <bits/stdc++.h>
using namespace std;

// neste tipo de implementacao nao precisamos saber qual e o elemento a ser removido

typedef pair<int,int> ii; // <element, "pointer" >
deque<ii> q;
int qtd_add , qtd_rem;

/*
	 i     j
	 A  B  C  D  E  F

---
	i =  qtd_add - aponta para a posicao do proximo a ser adcionado
	j =  qtd_rem - aponta para a posicao do proximo a ser excluido 
	
	remove um elemento...

---
	    i  j
	 A  B  C  D  E  F
	
	remove outro elemento

---
	      ij
	 A  B  C  D  E  F
*/


int getMinimum(){
	return q.front().second; // <elemento, minimo_absoluto>
}

void insere(int element){
	// enquanto o final da fila for maior que o elemento atual...
	while(!q.empty() && q.back().first > element) q.pop();
	q.push_back({element, qtd_add });
	qtd_add++;
}

void remove(){
	// se o minimo absoluto for a proxima posicao a ser excluida, entao excluimos
	if(!q.empty() && q.front().second == qtd_rem) q.pop_front();
	qtd_rem++;
}

int main(){
	
	
	
	return 0;
}
