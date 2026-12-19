/*	Algoritmo Offline
 * 	ordena querys e executa SqrtDecomposition
 * 	complexidade Q * sqrt(N)
 * 	operações inversiveis 
 */
 
 
#include <bits/stdc++.h>
using namespace std;
int const maxn = 1e5+100;


int sq;

struct qry{
	int l,r,id;
	qry(){}
	// importante a comparação das queries ser por bloco.
	bool operator < (const qry other){
		if(l/sq == other.l/sq) return r < other.r;
		return (l/sq) < (other.l/sq);
	}
};

vector<qry> Q;
int ans[maxn];
int arr[maxn];

int current_ans;

void remove(int i){ // remove elemento index i
	current_ans -= arr[i];
}

void add(int i){ // adiciona elemento de index i
	current_ans += arr[i];
}

void process(){
	sort(Q.begin(),Q.end());
	
	int i = 0,j = -1; 
	
	// se estou em i, ele esta adicionado
	// se estou em j, ele esta adicionado
	
	current_ans = 0;
	
	for(int k = 0 ; k < (int) Q.size() ; ++k){
		
		int L = Q[i].l;
		int R = Q[i].r;
		
		// seguir essa sequencia de "whiles"
		while(i > L){
			i--;
			add(i);
		}
		while( R > j){
			j++;
			add(j);
		}
		while(L > i){
			remove(i);
			i++;
		}
		while(j > R){
			remove(j);
			j--;
		}
		ans[Q[i].id] = current_ans;
	}
}



int main(){
	int n; // tamanho do array
	sq = ceil(sqrt(n)); // tamanho dos blocos
	return 0;
}
