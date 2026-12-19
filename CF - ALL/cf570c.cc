#include<bits/stdc++.h>
using namespace std;

#define left(x_) (2*x_)
#define right(x_) (2*x_+1)

struct node{
  char A,B;
  int q;
  node(char A = '*', char B = '*', int q = 0) : A(A),B(B),q(q) {}

};

node st[300000*4];
string s;
int N;

node une(node F, node S){
  int r = 0;
  if(F.B == S.A && F.B == '.') r++;
  return node(F.A,S.B,F.q+S.q+r);
}

void build(int l, int r, int no = 1){
  if(l == r) st[no] = node(s[l],s[r],0);
  else{
    int middle = (l+r)/2;
    build(l,middle,left(no));
    build(middle+1,r,right(no));
    st[no] = une(st[left(no)],st[right(no)]);
  }
}

void update(int l, int r, int pos, char letra, int no = 1){
  if(pos < l || pos > r) return;
  if(l == r && l == pos){
    st[no] = node(letra,letra,0);
  }
  else{
    int middle = (l+r)/2;
    update(l,middle,pos,letra,left(no));
    update(middle+1,r,pos,letra,right(no));
    st[no] = une(st[left(no)],st[right(no)]);
  }
}

node query(int l, int r,int i, int j,int no = 1){
  if(l > j || i > r) return 0;
  if(l >= i && j >= r) return st[no];
  int middle = (l+r)/2;
  return une(query(l,middle,i,j,left(no)),query(middle+1,r,i,j,right(no)));
}

int main(){
  freopen("in","r",stdin);
  int n,m; cin>>n>>m;
  cin>>s;
  N = s.size();
  build(0,N-1,1);
  while(m--){
    int p;
    char le;
    cin >> p >> le;
    update(0,N-1,p-1,le,1);
    node ans = query(0,N-1,0,N-1,1);
    cout << ans.q << '\n';
  }
  return 0;
}
