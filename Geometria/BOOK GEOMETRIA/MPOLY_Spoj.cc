/*
	dado um conjunto de pontos, quero um poligono convexo que tem o maior numero de vertices
	* primeiro ordeno pelo angulo sentido anti horario
	* pd.. faz um lado e vai para o proximo... se der pra parar cross(lado atual, ponto 0) >0 , posso parar nesse ponto
	ficou n^3
*/
#include <bits/stdc++.h>
using namespace std;
#define inf 0x3f3f3f3f
typedef long long ll;
#define maxn 110
#define pi (2.*acos(-1))

ll x[maxn],y[maxn];
int memo[maxn][maxn],n;

struct pt{
	ll x,y;
	double th;
	pt(){}
	pt(ll x, ll y) : x(x),y(y){
		th = atan2(y,x);
		if(0 > th) th += 2.*pi;
	}
	bool operator < (const pt other) const{
		return th < other.th;
	}
}P[maxn];

ll cross(int a, int b, int c){
	return (x[b]*y[c])+(y[a]*x[c])+(x[a]*y[b])-(x[b]*y[a])-(y[c]*x[a])-(x[c]*y[b]); 
}


// lado atual do poligono formado
int go(int i, int j){ // pt indice a, pt indice j	
	
	int &ref = memo[i][j];
	if(ref != -1) return ref;
	ref = -inf;
	
	if(cross(i,j,0)>0){
		 ref = 0; // da pra fechar o poligono 
	}
	
	for(int k = j+1 ; k <= n ; ++k){
		//~ cout << (cross(i,j,k)) << endl;
		if((cross(i,j,k) > 0)){
			//~ cout << i << "   "  << j << endl;
			ref =  max(ref,go(j,k)+1);
		}
	}
	return ref;
}

int main(){
	//~ freopen("in","r",stdin);
	
	while(scanf(" %d",&n) == 1 && n){
		x[0] = y[0] = 0;
		ll xx,yy;
		for(int i = 1 ; i <= n ; ++i){
			scanf(" %lld %lld",&xx,&yy);
			P[i-1] = pt(xx,yy);
		}
		sort(P,P+n);
		for(int i = 0 ; i < n ; ++i){
			x[i+1] = P[i].x;
			y[i+1] = P[i].y;
			//~ cout << x[i+1] << ' ' << y[i+1] << endl;
		}
		memset(memo,-1,sizeof memo);
		int ans = 0;
		//~ cout << go(0,0) << endl; 
		for(int i = 1 ; i <= n ; ++i){
			//~ cout << " >> " <<  go(0,i) << '\n';
			ans = max(ans,go(0,i)+2);
		}
		printf("%d\n",ans);
	}
	return 0;
}
