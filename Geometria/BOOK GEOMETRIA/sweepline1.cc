/*
	
	a interseccao de uma linha com um poligono e um ponto ou um 	unico segmento

	existem angulos que sao proibidos	e angulos que nos servem
	fazer uma varredura em todos os angulos
	// abre angulo
	// fecha angulo
	// query -> verifica se o angulo e bom,isto esta em um angulo
	proibido...
	// ou esta em todos os angulos permitidos ao mesmo tempo
*/
#include <bits/stdc++.h>
using namespace std;
typedef long double lf;
#define pi acos(-1)
#define maxn ((int)1e5+100)

int n,q;

struct pt{
	lf x,y;
	pt(lf x,lf y) : x(x),y(y){}
	pt(){}
	pt operator - (const pt other) const{
		return pt(x-other.x,y-other.y);
	}
};

lf cross(pt a, pt b, pt p){ return (a.y*p.x)+(a.x*b.y)+(b.x*p.y)-(a.x*p.y)-(b.y*p.x)-(a.y*b.x); }

#define ADD 0
#define QRY 1
#define REM 2


// type 0 add
// type 1 query
// type 2 remove
struct event{
	lf th;
	int type,id;
	event(){};
	event(lf th, int type, int id) : th(th),type(type),id(id){}
	bool operator < (const event other) const{
		if(fabs(th-other.th) < 1e-10) return type < other.type;
		return th < other.th;
	}
};


inline lf getangle(pt p){
	lf a = atan2(p.y,p.x);
	return 0. > a ? a+2.*pi : a;
}

int ans[maxn];
bool open[maxn];

vector<pt> P;
vector<event> E;

int active = 0;

void sweep(bool control){
	for(auto i : E){
		int type = i.type;
		int id = i.id;
		//~ cout << "ATIVOS " << active << endl;
		if(type == ADD){
			//~ cout <<" ABRE  : "<< P[id].x << " " << P[id].y << endl;
			if(open[id] == false) open[id] = true,active++;
		}
		else if(control && type == QRY){
			//~ cout << "QUERTY  " << active << endl;;
			ans[id] = max(ans[id],active);
		}
		else if(type == REM){
				//~ cout << "REMOVE " << endl;
				if(open[id]) active--;
				open[id] = false;
		}
	}
}


int main(){
	//~ freopen("in","r",stdin);
	
	scanf(" %d %d",&n,&q);
	int xx,yy;
	for(int i = 0 ; i < n ; ++i){
		scanf(" %d %d",&xx,&yy);
		P.push_back(pt(xx,yy));
	}
	
	for(int i = 0 ; i < q ; ++i){
		scanf(" %d %d",&xx,&yy);
		E.push_back(event(getangle(pt(-yy,xx)),QRY,i));
		E.push_back(event(getangle(pt(yy,-xx)),QRY,i));
	}
	
	int K = 0;
	
	// make other events
	for(int i = 0 ; i < n ; ++i){
		int nxt = (i+1)%n;
		int prv = i-1 == -1?n-1:i-1;
		if(cross(P[i],P[prv],P[nxt]) > 0){
			K++;
			//~ cout << "ADD EVENT" << endl;
			pt va = P[prv] - P[i];
			pt vb = P[nxt] - P[i];
			
			E.push_back(event(getangle(va),ADD,i));
			E.push_back(event(getangle(vb),REM,i));
			
			va = pt(-va.x,-va.y);
			vb = pt(-vb.x,-vb.y);
			
			E.push_back(event(getangle(va),ADD,i));
			E.push_back(event(getangle(vb),REM,i));
		} 
	}
	sort(E.begin(),E.end());
	//~ cout << "SIZE EVENTS  " << E.size() << endl;
	
	sweep(0);
	//~ cout << "\n\n\n";
	sweep(1);
	
	//~ cout << " K : " << K << endl;
	for(int i = 0 ; i < q ; ++i){
		//~ cout << ans[i] <<'\n'; 		
		printf(ans[i]==K?"Y\n":"N\n");
	}
	return 0;
}
