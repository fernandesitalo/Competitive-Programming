#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// posicao zero tem o digito menos significativo
vector<int> number;  // numero| 1 2 3 | vai ficar | 3 2 1 |
								// posicao 		| 0 1 2 |		        | 0 1 2 | 

ll memo[30][9*30][2];

// a pd vai do mais significativo -> menos significativo

// cheguei nesse 'idx' com essa soma, dai temos nosso recalculo
ll sumdig(int idx,int sumDigs ,bool limitando){

  if(idx == -1) return sumDigs;

	// cheguei nesse 'idx', com essa 'soma' 
	// e 'limtando'... já calculei isso?
  ll ref = memo[idx][sumDigs][limitando];
  if(ref != -1) return ref;

  ref = 0;

  int L = limitando ? number[idx] : 9;

  for(int i = 0 ; i <= L ; ++i){
    bool Continua_limitando = (limitando && number[idx] == i);
    ref += sumdig(idx-1,sumDigs+i,Continua_limitando);
  }

  return ref;
}





int main(){
  memset(memo,-1,sizeof memo);

  int n;
  while(cin>>n){
    number.clear();
    int aux = n;

//------- montagem do numero para pd-sumDigs -------
    while(n){
      number.push_back(n%10),
      n /= 10;
    }
// -------------------------------------------------
		cout << sumdig( number.size()-1 , 0 , 1 ) << endl;


// ----------- força bruta para teste ----------
    //~ int fb = 0;
    //~ for(int i = aux ; i > 0 ; --i){
      //~ int h = i;
      //~ while(h){
        //~ fb+=h%10,
        //~ h /= 10;
      //~ }
    //~ }
// --------------------------------------------


   

  }

  return 0;
}
