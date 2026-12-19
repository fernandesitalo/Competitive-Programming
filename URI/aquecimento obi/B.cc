#include<bits/stdc++.h>
using namespace std;


int main(){
  int n;cin>>n;
  string ida,volta;
  int e = 0,c = 0,qc = 0,qe = 0;
  for(int i = 0 ; i < n ; ++i){
    cin>>ida>>volta;


    if(ida == "chuva" && volta == "chuva"){
      if(qc == 0) c++,qc++;
    }


    if(ida == "sol" && volta == "chuva"){
      if(qe == 0) e++,qe++;
      qe--;
      qc++;
    }

    if(ida == "chuva" && volta == "sol"){
      if(qc == 0) c++,qc++;
      qc--;
      qe++;
    }
  }
  cout << c << ' ' << e << '\n';
  return 0;
}
