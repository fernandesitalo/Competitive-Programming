#include <bits/stdc++.h>
using namespace std;


int f[30],n;
string s;

int main()
{
  cin>>n>>s;
  for(int i = 0 ;s[i]; ++i)  f[s[i]-'a']++;
  int q = 0, t = 0;
  for(int i = 0 ; i < 30 ; ++i) q += (f[i] > 0), t += (f[i] > 0) ? f[i]-1 :0;
  q = 26-q;
  if(q >= t) cout << t << endl;
  else cout << "-1" << endl;

  return 0;
}
