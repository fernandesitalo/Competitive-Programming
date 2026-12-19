#include <bits/stdc++.h>
using namespace std;

int const maxn = 10000+10;

#define eps 1e-9

struct pt{
	double x,y;
	pt(){}
	pt(double x,double y): x(x),y(y){}
	bool operator == (const pt &other) const { return fabs(x-other.x)<eps && fabs(y-other.y)<eps;}
	bool operator < (const pt &other) const { // DETALHE IMPORTANTE!!!! 
		if(fabs(y-other.y) < eps) return x < other.x;
		return y < other.y;
	}
} P[maxn];

int N;

inline double dist(pt a, pt b){
	return hypot(a.x-b.x,a.y-b.y);
}

double ClosestPair(){
	// ordenado por x
	sort(P,P+N,[&](const pt& a,const pt& b){ return a.x < b.x;});
	
	
	set<pt> box;	
	// caixa delimitadora da varedura
	// borda direita em x do ponto atual
	// borda esquerda em x-best (x do ponto atual)
	// borda superior em y+best (y do ponto atual)
	// botda inferior em y-best (y do ponto atual)
	// !!!!a caixa sera ordena por y!!!!!!
	
	set<pt>::iterator it;
	
	box.insert(P[0]);
	
	double best = 10000000;
	
	int left = 0; // ponto mais a esquerda.
	
	for(int i = 1 ; i < N ; ++i){
		
		while(i > left && (P[i].x - P[left].x) > best)  box.erase(P[left++]);
		
		// pega vertice mais a esquerda e mais a baixo
		it = box.lower_bound(  pt(P[i].x - best,P[i].y - best) ); 
		
		// vai ate o vertice mais em cima
		for( ;it != box.end() &&  (P[i].y + best + eps >= (it->y)) ; ++it ){

			best = min(best,dist(P[i],*it));
		}
		
		box.insert(P[i]);
	}
	return best;
}


int main(){
	//~ freopen("in","r",stdin);
	while(scanf("%d",&N) && N ){
		for(int i = 0 ; i < N ; ++i)scanf(" %lf %lf",&P[i].x,&P[i].y);
		printf("%lf\n",ClosestPair());
	}
	return 0;
}
