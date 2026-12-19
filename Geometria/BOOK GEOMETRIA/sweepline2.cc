/*
	linha verticais e horizontais
	quero a soma de todas unidades das linhas
	se as linhas soprepoem, contar a unidade somente uma vez
	sweep line 
	
	abre linha
	fecha linha
	query -> linha vertical
	usamos fenwick para representar as linhas verticais ativas]
	
*/

#include <bits/stdc++.h>
using namespace std;
int const maxn = 1e5+100;

#define T_ADD 0
#define T_VER 1
#define T_REM 2

typedef long long ll;

ll ft[4*maxn];
//~ int N; // maior Y + offset
ll Q(int p){
	ll r = 0;
	for(; p ;p -= p&-p) r+= ft[p];
	return r;
}
void U(int p, ll v){
	for(; (3*maxn) > p; p += p&-p) ft[p] += v;
}

typedef long long ll;

struct pt{
		ll x,y;
		pt(){x=y=0;}
		pt(ll x, ll y):x(x),y(y){}
		bool operator < (const pt other) const{
			return x < other.x;
		}
};

struct seg{
	pt l,r;
	seg(){}
	seg(pt l, pt r) : l(l),r(r){}
}segment[maxn];

struct event{
	int type;
	int idseg;
	pt p;
	event(){}
	event(int t, int i, pt p) : type(t),idseg(i),p(p){}
	bool operator < (const event other) const {
		if(p.x == other.p.x) return type < other.type;
		return p.x < other.p.x;
	}
};


vector<event> E;
map<int,int> mp;
// arrumar : preciso de consultas rapidas
ll varre(){
	ll inter = 0;
	sort(E.begin(),E.end());
	int n = E.size();
		
	for(int i = 0 ; i < n ; ++i){
		int id = E[i].idseg;
		int ty = E[i].type;
		
		if(ty == T_ADD){
			int esq = mp[segment[id].l.y];
			//~ int dir = mp[segment[id].r.x];
			U(esq,+1);
			//~ cout << " >>>   " << Q(esq+10) << endl;
			//~ U(dir+1,-1);
		}
		else if(ty == T_REM){
			int esq = mp[segment[id].l.y];
			//~ int dir = mp[segment[id].r.x];
			U(esq,-1);
			//~ cout << Q(esq) << endl;
			//~ U(dir+1,+1);
		}
		else if(ty == T_VER){
			//~ cout << " ::::   " << Q(mp[segment[id].r.y]) - Q(mp[segment[id].l.y]-1) << endl;
			inter += Q(mp[segment[id].r.y]) - Q(mp[segment[id].l.y]-1);
		}
	}
	return inter;
	
}

#define pb push_back

bool cmph(seg a, seg b){
	if(a.l.y == b.l.y){
		if(a.l.x == b.l.x)	return a.r.x < b.r.x; // termina primeiro	
		return a.l.x < b.l.x;	// comeca primeiro
	}
	return a.l.y < b.l.y; // menor
}

bool cmpv(seg a, seg b){ 
	if(a.l.x == b.l.x){
		if(a.l.y == b.l.y) return a.r.x < b.r.x; // termina primeiro
		return a.l.y < b.l.y; // comeca primeiro
	}
	return a.l.x < b.l.x; // menor
}

int main(){

	//~ freopen("in","r",stdin);
	int n;
	vector<seg> V,H;
	pt l,r;
	
	set<int>vals;
	
	ll total = 0;
	
	cin>>n;
	for(int i = 0 ; i < n ; ++i){
		cin>>l.x>>l.y>>r.x>>r.y;
		vals.insert(l.x);
		vals.insert(r.x);
		vals.insert(l.y);
		vals.insert(r.y);
		if(l.x == r.x){// vertical
			if(l.y > r.y) swap(l,r);
			V.pb(seg(l,r));
		}else{ // horizontal
			if(l.x > r.x) swap(l,r);
			H.pb(seg(l,r));
		}
	}
	int cnt = 1;
	for(auto i : vals)	mp[i] = cnt++;
	cnt = 0;
	sort(H.begin(),H.end(),cmph);
	sort(V.begin(),V.end(),cmpv);
	seg atual;
	for(int i = 0 ; i < (int) H.size() ; ++i){
		if(i == 0) atual = H[i];
		else{
				if( atual.l.y == H[i].l.y && H[i].l.x <= atual.r.x) atual.r.x = max(atual.r.x,H[i].r.x);
				else {
					segment[cnt] = atual;
					total += atual.r.x-atual.l.x+1;
					E.pb(event(T_ADD,cnt,atual.l));
					E.pb(event(T_REM,cnt,atual.r));
					atual = H[i];
					cnt++;
				}
		}
	}
	if(H.size() > 0){
		segment[cnt] = atual;
		total += atual.r.x-atual.l.x+1;
		E.pb(event(T_ADD,cnt,atual.l));
		E.pb(event(T_REM,cnt,atual.r));
		cnt++;
	}
	
	for(int i = 0 ; i < (int) V.size() ; ++i){
		if(i == 0) atual = V[i];
		else{
				if(atual.l.x == V[i].l.x && V[i].l.y <= atual.r.y) atual.r.y = max(atual.r.y,V[i].r.y);
				else {
					segment[cnt] = atual;
					total += atual.r.y-atual.l.y+1;
					E.pb(event(T_VER,cnt,atual.l));
					atual = V[i];
					cnt++;
				}
		}
	}
	if(V.size() > 0){
		segment[cnt] = atual;
		total += atual.r.y-atual.l.y+1;
		E.pb(event(T_VER,cnt,atual.l));
		cnt++;
	}
	
	//~ sort(E.begin(),E.end());
	//~ for(auto i : E){
		//~ cout << i.type << "   " << i.idseg << "    ("<<i.p.x<< "," << i.p.y <<")\n";
	//~ }
	
	//~ cout << total << "\n";
	//~ cout << varre() << '\n';
	cout << total - varre() << '\n';
	return 0;
}
