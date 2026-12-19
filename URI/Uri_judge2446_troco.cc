#include <bits/stdc++.h>
using namespace std;

int coin[1001];
int pd[100001][1001];
int N;


bool F(int disp, int idx){
	
	if(disp == 0) {N = -1 ;return true;}
	if(idx >= N ||  disp < 0) return false;
	
	if(pd[disp][idx] != -1 ) return pd[disp][idx];
	
	return (pd[disp][idx] = (F(disp,idx+1) || F(disp - coin[idx],idx+1)));	
}


int main(){
	int v;
	scanf(" %d %d",&v,&N);	
	for(int i = 0 ; i < N ; ++i) scanf(" %d",coin+i);
	
	for(int i = 0 ; i <= v ; ++i)
		for(int j = 0 ; j <= N ; ++j)
			pd[i][j] = -1;
	
	
	puts(F(v,0)?"S":"N");	
	return 0;
}
