#include <bits/stdc++.h>
using namespace std;


int f(char c){
	if(isalpha(c)){
		if(c <= 'Z') return c-'A'+10;
		return c-'a'+10+26;
	}	
	return c-'0';
}


int main(){ // um problema facil
	
	
	//~ freopen("in","r",stdin);
	string n;
	
	int idx = 0;
	
	int vet[200];
	
	for(int i = '0'; i <= '9' ;++i) vet[i] = idx++;
	for(int i = 'A'; i <= 'Z' ; ++i) vet[i] = idx++;
	for(int i = 'a'; i <= 'z' ; ++i) vet[i] = idx++;
	
	
	while(cin>>n){
		
		int maior = 0;
		int soma = 0;
		int aux = 0;
		
		
		for(int i = n[0]=='-'?1:0 ; n[i] ; ++i){
			aux = vet[(int)n[i]];
			soma += aux;
			maior = max(maior,aux);
		}
		
		
		cerr << soma << "  " << maior << endl;
		
		if(2 > maior) maior = 1;
		
		while(maior < 62 && soma % maior != 0)maior++;
		
		if(maior < 62) printf("%d\n",maior+1);
		else puts("such number is impossible!");
	}
	return 0;	
}
