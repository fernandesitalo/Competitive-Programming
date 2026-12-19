#include <bits/stdc++.h>
#define INF 0x3F3F3F3F
#define MAXN 100001
using namespace std;

struct node{
	int Min;
	int Max;
	
	node(){}
	node(int a, int b){
		Min = a;
		Max = b;
	}
};

int vet[MAXN];
node st[MAXN*4];

void build(int root, int l, int r){
	if(l == r) {st[root].Min = st[root].Max = vet[l];return;}
	
	int noL = root*2;
	int noR = noL +1;
	int middle = (l+r)/2;
	
	build(noL,l,middle);
	build(noR,middle+1,r);
	
	st[root].Max = max( st[noR].Max,st[noL].Max);
	st[root].Min = min( st[noR].Min,st[noL].Min);	
}

void update(int root, int l, int r, int pos, int value){
	
	if(!(l <= pos && pos <= r)) return;
	
	if(l == r && l == pos) {st[root] = node(value,value);return;}
	
	int noL = root*2;
	int noR = noL +1;
	int middle = (l+r)/2;
	
	update(noL,l,middle,pos,value);
	update(noR,middle+1,r,pos,value);
	
	st[root].Max = max( st[noR].Max,st[noL].Max);
	st[root].Min = min( st[noR].Min,st[noL].Min);
}

// ----l ------r ---
// --- i ----- j---

node query(int root, int l , int r, int i , int j){
	
	if(i > r || j < l) return node(INF,-INF);
	
	if(l >= i && j >= r) return st[root];
	
	int noL = root*2;
	int noR = noL +1;
	int middle = (l+r)/2;
	
	node vl = query(noL,l,middle,i,j); 
	node vr = query(noR,middle+1,r,i,j);
	
	return node( min(vl.Min,vr.Min),max(vl.Max,vr.Max) );
}




int main(){
	
	
	//freopen("in","r",stdin);
	
	int n,q;
	
	while(scanf(" %d",&n)!= EOF){
		for(int i = 0 ; i < n ; ++i) scanf(" %d",&vet[i]);
		
		build(1,0,n-1);
		
		scanf(" %d",&q);
		int a,b,c;
		while(q--){
			scanf(" %d %d %d",&a,&b,&c);
			if(a == 1){
				update(1,0,n-1,b-1,c);
			}
			else{
				node ans = query(1,0,n-1,b-1,c-1);
				printf("%d\n",ans.Max - ans.Min);
			}
		}
	}
	return 0;
}
