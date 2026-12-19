#include <bits/stdc++.h>
using namespace std;


int pd[100000][101];
int peso[101];
int qtd[101];
int N;

int K(int disp,int index){
	if(disp == 0 || index == N) return 0;
	
	if(pd[disp][index] != -1) return pd[disp][index];
	
	pd[disp][index] = K(disp,index+1);
	
	if(disp >= peso[index])
		pd[disp][index] = max(pd[disp][index],qtd[index] + K(disp-peso[index],index+1));
	
	return pd[disp][index];
}


int main(){ //freopen("in","r",stdin);
	
	int t,w;
	int x = 1;
	for(scanf(" %d",&t);t--;){
		
		scanf(" %d %d",&N,&w);
		
		for(int i = 0 ; i < N ; ++i) scanf(" %d %d",&qtd[i],&peso[i]);
		
		memset(pd,-1,sizeof pd);
		
		printf("Galho %d:\n",x++);
		printf("Numero total de enfeites: %d\n\n",K(w,0));	
	}
	return 0;
}
