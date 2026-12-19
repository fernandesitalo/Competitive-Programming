/*
	Merge Sort Tree : Segment tree + ideia de mergeSort 
	- ONLINE
	- 
	Querie Padrão: qntd de elementos menores ou iguais a K no intervalo de 'L' a 'R'
	Complexidade da Querie : log(n)*log(n)  -> log da busca na arvore + log da busca binaria
	
	Complexidade de Construção: nlogn 
	
	Não tem Update!! 
	
	funcao merge C plus plus (ou fazer na unha): unir 2 vetores ordenados
		* vector<int> ans(v1.size()+v2.size()); // reserva espaço
		* merge(v1.begin(),v1.end(),v2.rbegin(),v2.rend(),ans.begin); // une
	
*/


#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;

#define M ((l+r)/2)
#define L (no<<1)
#define R (L+1)

vector<int> mt[4*maxn];
int vet[maxn];

vector<int> merge(const vector<int> &a,const vector<int> & b){
	vector<int> ans(a.size()+b.size());
	merge(a.begin(),a.end(),b.rbegin(),b.rend(),ans.begin());
	return ans;
}

void build(int no,int l, int r){
	if(l == r){
		 mt[no] = {vet[l]};
	}else{
		build(L,l,M),build(R,M+1,r);
		mt[no] = merge(mt[L],mt[R]);
	}
}

int query(int no, int l, int r, int posl, int posr,int k){
	
	if(l > posr || r < posl ) return 0;
	
	if(l >= posl && r <= posr){
		return (upper_bound(mt[no].begin(),mt[no].end(),k) - mt[no].begin());
	}
	
	return query(L,l,M,posl,posr,k) + query(R,M+1,r,posl,posr,k);
}


int main(){
	
	int n;
	cin>>n;
	for(int i = 0 ; i < n ; ++i) cin>>vet[i];
	build(1,0,n-1);
	while(1){
		int l,r,k;
		cin>>l>>r>>k;
		cout << query(1,0,n-1,l-1,r-1,k) << '\n';
	}
	
	return 0;
}
