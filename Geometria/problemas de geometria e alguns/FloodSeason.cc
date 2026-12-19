// existe uma polininha... xi < xi+1 sempre..
// vou jogar agua sobre essa linha.. quero saber o quanto de area fica
// coberta de agua... iram formar poligonos ... 
// encontrar poligonos e calcular area...
// compĺexidade O(n)

#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e5+100;
int x[maxn],y[maxn];
bool mark[maxn];
#define xx first
#define yy second
 
int l[maxn],r[maxn];
 
typedef pair<long double,long double> pt;
 
long double get(long double x0,long double y0,long double x1,long double y1,long double h){
 return (+(y0*x1)+(x0*h)-(h*x1)-(x0*y1) ) / (y0-y1);
}
 
vector<pt> make1(int l, int r){ // quando y[r] > y[l]
 vector<pt> v;
 for(int i = l ; i < r ; ++i){
	 if(i != l) mark[i] = true;
   v.push_back(pt(x[i],y[i]));
 }
 v.push_back(pt(get(x[r],y[r],x[r-1],y[r-1],y[l]),y[l]));
 v.push_back(pt(x[l],y[l]));
 return v;
}
 
vector<pt> make2(int l, int r){		// quando y[l] > y[r]
 vector<pt> v;
 for(int i = r ; i > l ; --i){
   v.push_back(pt(x[i],y[i]));
 }
 v.push_back(pt(get(x[l],y[l],x[l+1],y[l+1],y[r]),y[r]));
 v.push_back(pt(x[r],y[r]));
 return v;
}
 
long double area(vector<pt> P){
 long double A = 0.0,x1,y1,x2,y2;
 for(int i = 0 ; i < (int)P.size()-1 ; ++i){
   x1 = P[i].xx; x2 = P[i+1].xx;
   y1 = P[i].yy; y2 = P[i+1].yy;
   A += (x1*y2 - x2*y1);
 }
 return fabs(A);
}
 
int main(){
	//~ freopen("fin","r",stdin);
 
	cin.sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
 
	int n;
	cin >> n;
	for(int i = 0 ; i < n ; ++i) cin >> x[i] >> y[i];
	
	long double ans = 0;

// borda esquerda da polilinha, assumindo ser a maior ate agr, da esq para dir
	mark[0] = true;
	int ymax = y[0];
	for(int i = 1 ; i < n ; ++i){
		mark[i] = (y[i] >= ymax); // se y[i] eh maior que o maior, entao esse ponto pode ser uma borda
		ymax = max(y[i],ymax);
	}

// borda esquerda da polilinha, assumindo ser a maior ate agr, da dir para esq
	ymax = y[n-1];
	mark[n-1] = true;	
	for(int i = n-2 ; i >= 0 ; --i){
// se y[i] eh maior que maior ou já pode ser uma borda
// entao vamos assumir que tambem pode ser uma borda
		mark[i] = (mark[i] || y[i] >= ymax); 
		ymax = max(ymax,y[i]);
	}
	// portanto os pontos falsos com certeza fazem
	// parte do casco de um poligono... que armazena agua.
	// Considerar o primeiro e o ultimo ponto verdadeiro
	// entre conjunto de pontos falsos em mark[].
	
	
	int i = 0;
	while(n > i){
		
		if(mark[i] == 0){
			i++;continue;
		}
		
		vector<pt> P;
		P.push_back( pt(x[i],y[i]) ); // borda esq
		int ini = i;
		i++;
		while(n > i && mark[i] == 0){
			P.push_back( pt(x[i],y[i]) );
			i++;
		}
		P.push_back( pt(x[i],y[i]) );	// borda dir
		int fin = i;
		if(fin-ini+1 >= 3){
			if(y[ini] <= y[fin]){
				ans += area(make1(ini,fin));
			}else{
				ans += area(make2(ini,fin));
			}
		}
	}
 
	cout << fixed << setprecision(10) << ans/2.0 << '\n';
 
	return 0;
}
