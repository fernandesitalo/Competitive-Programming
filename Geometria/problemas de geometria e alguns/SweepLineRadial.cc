#include <bits/stdc++.h>
 
using namespace std;
 
typedef long double lf;
const lf PI = acos(-1.0);
 
// ESPAÇO PARA DESENHO











//
struct pt{
lf x,y;
pt(lf x, lf y) : x(x),y(y) {}
pt(){}
pt operator - (const pt other) const{
return pt(x-other.x,y-other.y);
}
};
 
struct circle {
    pt c;
    lf r;
    circle(pt p, lf r) : c(p), r(r) {};
    circle() {}
};
 
 
struct event {
    lf angle;
    int type;
    bool operator < (const event& other) const {
      if(fabs(angle-other.angle) < 1e-9) return type < other.type;
      return angle < other.angle;
    }
};
 
 
lf arrumaRange(lf angle) {
    while(angle > 2*PI) angle -= 2*PI;
    while(angle < 0) angle += 2*PI;
    return angle;
}
 
int main() {
 
    cin.sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int t; 
    cin >> t;
    vector<circle> v;
    while (t--) {
        int n; cin >> n;
        v.clear();
        for (int i = 0; i < n; i++) {
            lf x, y, r;
            cin >> x >> y >> r;
            pt c(x,y);
            circle circ(c, r);
            v.push_back(circ);
        }
       
        int ans = 0;
        for(int i=0; i<n; i++) {
            vector<event>e;
            int ativos = 0;
           
            for(int j=0; j<n; j++) {
                if(i==j) continue;
                lf d = hypot(v[j].c.x-v[i].c.x,v[j].c.y-v[i].c.y);
                lf a = atan2(v[j].c.y - v[i].c.y, v[j].c.x - v[i].c.x);
               
                event start, end;
                start.type = 0;
                end.type = 1;
 
                start.angle = arrumaRange(a - asin((v[j].r-v[i].r)/d));
                end.angle = arrumaRange(a + asin((v[j].r+v[i].r)/d));
               
                e.push_back(start);
                e.push_back(end);
               
                if(start.angle > end.angle) ativos++; // SEMPRE TRATAR ESSE CASO, COMEÇA ANTES DO 360 E ACABA DEPOIS...
 
                start.angle = arrumaRange(a - asin((v[j].r+v[i].r)/d) + PI);
                end.angle = arrumaRange(a + asin((v[j].r-v[i].r)/d) + PI);
                e.push_back(start);
                e.push_back(end);
               
                if(start.angle > end.angle) ativos++;// SEMPRE TRATAR ESSE CASO, COMEÇA ANTES DO 360 E ACABA DEPOIS...
            }
           
           
            sort(e.begin(), e.end());
 
            for(int j=0; j < (int) e.size(); j++) {
                ativos += (e[j].type==0?1:-1);
                ans = max(ans,ativos);
            }
           
        }
        cout << ans+1 << endl;
    }
}