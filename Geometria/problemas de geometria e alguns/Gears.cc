// dado dois poligonos e dois pontos, cada poligono serah rotacionado
// em torno de um desses pontos.... poligono A no ponto P
// poligono B no ponto Q
// sao rotacionados com velocidade constante..
// havera interseccao ou nao?!
// como vetocidades sao constantes n existe preocupação com isso...
// rotacinar os pontos no poligno e nao o contrario...
// inverter problema!
// para o poligono A.. pegar o vetor A[i]-P e colocar em Q .: A[i]-P+Q
// esse sera o centro, o raio sera dist(P,Q)
// se existe algum lado que intercepta a cincuferencia, entao houve colisão
#include <bits/stdc++.h>
using namespace std;

struct pt{
	long long x,y;
	pt(long long x,long long y) : x(x),y(y){}
	pt operator - (const pt other) const{
		return pt(x-other.x,y-other.y);
	}
	pt operator + (const pt other) const{
		return pt(x+other.x,y+other.y);
	}
	pt(){}
}P,Q;

#define EPS 1e-9

long double dist(pt a, pt b){
	return hypot(a.x-b.x,a.y-b.y);
}

inline int cmp(long double x,long double y = 0){
  return (x <= y + EPS) ? (x+EPS < y) ? -1 : 0 : 1;
}
long double norma2(pt p){ return p.x*p.x+p.y*p.y; }
long double cross(pt a,pt b){ return a.x*b.y - a.y*b.x; }

long double distmin(pt r, pt p, pt q){
  pt A = r-p,B = r-q, C = p-q;
  long double a = norma2(A),b = norma2(B),c = norma2(C);
  if (cmp(b, a+c) >= 0) return sqrt(a);
  if (cmp(a, b+c) >= 0) return sqrt(b);
  return fabs(cross(A,B))/sqrt(c);
}

long double distmax(pt p, pt a, pt b){
	return max(dist(p,a),dist(p,b));
}

bool check(pt centro, long double raio, pt a, pt b){
	long double mn = distmin(centro,a,b);
	long double mx = distmax(centro,a,b);
	return cmp(raio,mn) >= 0 and cmp(mx,raio) == 1;
}


int main(){
	//~ freopen("in","r",stdin);
	int n,m;
	vector<pt> A,B;
	cin >> P.x >> P.y;
	cin >> n;
	for(int i = 0,a,b ; i < n ; ++i){
		cin >> a >> b;
		A.push_back({a,b});
	}
	cin >> Q.x >> Q.y;
	cin >> m;
	
	long double raio = dist(P,Q);
	
	for(int i = 0,a,b ; i < m ; ++i){
		cin >> a >> b;
		B.push_back({a,b});
	}
	
	for(int i = 0 ; i < n ; ++i){
		pt centro = A[i] - P + Q;
		for(int j = 0 ; j < m ; ++j){
			if( check(centro,raio,B[j],B[(j+1)%m]) ){
				return cout << "YES\n",0;
			}
		}
	}
	swap(A,B);
	swap(n,m);
	swap(P,Q);
	for(int i = 0 ; i < n ; ++i){
		pt centro = A[i] - P + Q;
		for(int j = 0 ; j < m ; ++j){
			if( check(centro,raio,B[j],B[(j+1)%m]) ){
				return cout << "YES\n",0;
			}
		}
	}
	return cout << "NO\n",0;
}
