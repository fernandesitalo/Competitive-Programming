#include <bits/stdc++.h>
#define MAXN 1000
using namespace std;

int N;
int pd[601];
int tempo[101];
int pontos[101];

int M(int disp){
	if(disp == 0) return 0;
	
	if(pd[disp] != -1) return pd[disp];
	
	pd[disp] = 0;
	
	for(int i = 0 ; i < N ; ++i){
		if(disp >= tempo[i])
			pd[disp] = max(pd[disp],pontos[i] + M(disp - tempo[i]));
	}
	
	
	return pd[disp];
}








int main(){	
	
//freopen("en","r",stdin);
	
	int D;
	int x = 1;
	while(scanf(" %d %d",&N,&D),D||N){		
		for(int i = 0 ; i < N ; ++i)scanf(" %d %d",&tempo[i],&pontos[i]);
		memset(pd,-1,sizeof pd);		
		printf("Instancia %d\n%d\n\n",x++,M(D));
	}
	return 0;
}
