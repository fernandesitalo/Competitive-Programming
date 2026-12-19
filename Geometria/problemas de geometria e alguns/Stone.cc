// dado 2e5 vetores quero saber a distancia^2 maxima que consigo atingir
// 1) ordenar pelo angulo dos vetores 
// 2) fazer two pointers - pegando sempre "180 graus"
// todos vetores a direita ou a esquerda de um vetor i... 
// 3) só passou quando SOMOU vetores que estao no mesmo angulo
#include <bits/stdc++.h>
using namespace std;
const int maxn = 2e5+100;

typedef pair<long long,long long> pt;
#define xx first
#define yy second
#define pi acos(-1)
pt P[maxn];
int n;
long long ans = 0;

void getBest(long long X, long long Y){
    ans = max(ans,X*X+Y*Y);
}

long long cross(pt a, pt b, pt p){ 
    return (a.yy*p.xx)+(a.xx*b.yy)+(b.xx*p.yy)-(a.xx*p.yy)-(b.yy*p.xx)-(a.yy*b.xx); 
}

void pre() {
  int m = 0;
  for (int i = 1; i < n; ++i) {
    if (fabs(atan2(P[m].yy,P[m].xx) - atan2(P[i].yy,P[i].xx)) < 1e-13) {
		P[m].xx += P[i].xx;
		P[m].yy += P[i].yy;
    }
    else{
		m++;
		P[m] = P[i];
    }
  }
  n = m + 1;
}

int main(){
	
    //~ freopen("in","r",stdin);
    cin.sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin >> n;
    int cnt = 0;
    long long X,Y;
    for(int i = 0 ; i < n; ++i){
		cin >> X >> Y;
		if(X*X+Y*Y){
			P[cnt].xx = X;
			P[cnt].yy = Y;
			cnt++;
		}
	}
	n = cnt;
    
    sort(P,P+n,[&](const pt &a,const pt &b){
        return atan2(a.yy,a.xx) < atan2(b.yy,b.xx);
    });
    
    pre();
    
    X = P[0].xx,Y = P[0].yy;
    for(int i = 0,j = 1 ; i < n ; ++i){
        pt c(-P[i].xx,-P[i].yy);
		getBest(X,Y);
        while( n > j-i && cross(P[j%n],P[i],c) <= 0){
            X += P[j%n].xx, Y += P[j%n].yy;
            j++;
            getBest(X,Y);
        }    
        getBest(X,Y);	
        X -= P[i].xx,Y -= P[i].yy;
    }
    cout << ans << '\n';
    return 0;
}
