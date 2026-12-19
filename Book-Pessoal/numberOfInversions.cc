/*
	> numero de inversoes para ordenar um vetor
	> nlgn com fenwick
	> vetor 1-indexado
*/

#include <bits/stdc++.h>
using namespace std;
int const maxn = 1e5+100;
int A[maxn];
int ft[maxn];
int N;

int query(int p){
	int ret = 0;
	for(; p ; p -= p&-p) ret += ft[p];
	return ret;
}

void update(int p, int value){
	for( ; N >= p; p += p&-p) ft[p]+=value;
}

int getNumberInversions(){
	int ni = 0; // number of inversions
	for(int i = 1 ; i <= N ; ++i){
		// (i-1) equivale a quantidade de numeros atuais.... mesmo que query(N)
		//
		ni += (i-1) - query(A[i]);
		update(A[i],1);
	}
	return ni;
}

int main(){
	N = 5;
	A[1] = 1;
	A[2] = 5;
	A[3] = 3;
	A[4] = 4;
	A[5] = 2;
	cout << getNumberInversions() << '\n';
	return 0;
}
