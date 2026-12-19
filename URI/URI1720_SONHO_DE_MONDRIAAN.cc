#include<bits/stdc++.h>
using namespace std;

typedef long long ll;


int L,C;

class TO{
	public:
	
	vector<int> t;
	
	TO(){t.assign(L,0);}
	
	bool operator < (TO other) const{
		return t < other.t;
	}
	
	bool CVertical(){
		for(int j = 0 ; j < C ; ++j) // fixa coluna
			for(int i = 0 ; i < L ; ++i){
				
				if((t[i] & (1 << j)) == false){// linha i, coluna j
					if(i+1 < L && ((t[i+1]&(1<<j)) == false)){
						t[i] = t[i] | (1<<j);
						t[i+1] = t[i+1] | (1<<j);
						
						return true;
					}
					return false;
				}
			}
				
		return false;
	}
	
	bool CHorizontal(){
		for(int j = 0 ; j < C ; ++j) // fixa coluna
			for(int i = 0 ; i < L ; ++i){
				
				if((t[i] & (1 << j)) == false){ // linha i, coluna j
					if(j+1 < C && ((t[i] & (1<<(j+1))) == false)){
						t[i] = t[i] | (1<<j);
						t[i] = t[i] | (1<<(j+1));
						return true;
					}
					return false;
				}
			}
		return false;
	}
	
	bool Cheio(){
		for(int i = 0 ; i < L ; ++i)
			for(int j = 0 ; j < C ; ++j){
				if((t[i]&(1<<j)) == false) return false;
			}
		return true;
	}
};


map<TO,ll> memo;

ll F(TO o){
	
	if(o.Cheio()) return 1LL;
	
	if(memo.find(o) != memo.end() ) return memo[o];
	
	TO aux = o;
	ll ret = 0;
	if( aux.CVertical() ) ret += F(aux);
	aux = o;
	if( aux.CHorizontal() ) ret += F(aux); 
	
	return memo[o] = ret;
}




int main(){
	//~ freopen("in","r",stdin);
	//~ freopen("out","w",stdout);
	
	
	
	ll pd[13][13];
	
	//~ for(int i = 1 ; i < 12 ; ++i){
		//~ for(int j = 1 ; j < 12 ; ++j){	
//~ memo.clear();
			//~ L = i;
			//~ C = j;
			//~ pd[i][j] = pd[j][i] = F(TO());
			//~ printf("  pd[%d][%d] = %lldLL;\n",L,C,F(TO()));
		//~ }
	//~ }
	
	//~ return 0;
	
	  pd[1][1] = 0LL;
  pd[1][2] = 1LL;
  pd[1][3] = 0LL;
  pd[1][4] = 1LL;
  pd[1][5] = 0LL;
  pd[1][6] = 1LL;
  pd[1][7] = 0LL;
  pd[1][8] = 1LL;
  pd[1][9] = 0LL;
  pd[1][10] = 1LL;
  pd[1][11] = 0LL;
  pd[2][1] = 1LL;
  pd[2][2] = 2LL;
  pd[2][3] = 3LL;
  pd[2][4] = 5LL;
  pd[2][5] = 8LL;
  pd[2][6] = 13LL;
  pd[2][7] = 21LL;
  pd[2][8] = 34LL;
  pd[2][9] = 55LL;
  pd[2][10] = 89LL;
  pd[2][11] = 144LL;
  pd[3][1] = 0LL;
  pd[3][2] = 3LL;
  pd[3][3] = 0LL;
  pd[3][4] = 11LL;
  pd[3][5] = 0LL;
  pd[3][6] = 41LL;
  pd[3][7] = 0LL;
  pd[3][8] = 153LL;
  pd[3][9] = 0LL;
  pd[3][10] = 571LL;
  pd[3][11] = 0LL;
  pd[4][1] = 1LL;
  pd[4][2] = 5LL;
  pd[4][3] = 11LL;
  pd[4][4] = 36LL;
  pd[4][5] = 95LL;
  pd[4][6] = 281LL;
  pd[4][7] = 781LL;
  pd[4][8] = 2245LL;
  pd[4][9] = 6336LL;
  pd[4][10] = 18061LL;
  pd[4][11] = 51205LL;
  pd[5][1] = 0LL;
  pd[5][2] = 8LL;
  pd[5][3] = 0LL;
  pd[5][4] = 95LL;
  pd[5][5] = 0LL;
  pd[5][6] = 1183LL;
  pd[5][7] = 0LL;
  pd[5][8] = 14824LL;
  pd[5][9] = 0LL;
  pd[5][10] = 185921LL;
  pd[5][11] = 0LL;
  pd[6][1] = 1LL;
  pd[6][2] = 13LL;
  pd[6][3] = 41LL;
  pd[6][4] = 281LL;
  pd[6][5] = 1183LL;
  pd[6][6] = 6728LL;
  pd[6][7] = 31529LL;
  pd[6][8] = 167089LL;
  pd[6][9] = 817991LL;
  pd[6][10] = 4213133LL;
  pd[6][11] = 21001799LL;
  pd[7][1] = 0LL;
  pd[7][2] = 21LL;
  pd[7][3] = 0LL;
  pd[7][4] = 781LL;
  pd[7][5] = 0LL;
  pd[7][6] = 31529LL;
  pd[7][7] = 0LL;
  pd[7][8] = 1292697LL;
  pd[7][9] = 0LL;
  pd[7][10] = 53175517LL;
  pd[7][11] = 0LL;
  pd[8][1] = 1LL;
  pd[8][2] = 34LL;
  pd[8][3] = 153LL;
  pd[8][4] = 2245LL;
  pd[8][5] = 14824LL;
  pd[8][6] = 167089LL;
  pd[8][7] = 1292697LL;
  pd[8][8] = 12988816LL;
  pd[8][9] = 108435745LL;
  pd[8][10] = 1031151241LL;
  pd[8][11] = 8940739824LL;
  pd[9][1] = 0LL;
  pd[9][2] = 55LL;
  pd[9][3] = 0LL;
  pd[9][4] = 6336LL;
  pd[9][5] = 0LL;
  pd[9][6] = 817991LL;
  pd[9][7] = 0LL;
  pd[9][8] = 108435745LL;
  pd[9][9] = 0LL;
  pd[9][10] = 14479521761LL;
  pd[9][11] = 0LL;
  pd[10][1] = 1LL;
  pd[10][2] = 89LL;
  pd[10][3] = 571LL;
  pd[10][4] = 18061LL;
  pd[10][5] = 185921LL;
  pd[10][6] = 4213133LL;
  pd[10][7] = 53175517LL;
  pd[10][8] = 1031151241LL;
  pd[10][9] = 14479521761LL;
  pd[10][10] = 258584046368LL;
  pd[10][11] = 3852472573499LL;
  pd[11][1] = 0LL;
  pd[11][2] = 144LL;
  pd[11][3] = 0LL;
  pd[11][4] = 51205LL;
  pd[11][5] = 0LL;
  pd[11][6] = 21001799LL;
  pd[11][7] = 0LL;
  pd[11][8] = 8940739824LL;
  pd[11][9] = 0LL;
  pd[11][10] = 3852472573499LL;
  pd[11][11] = 0LL;

	
	
	while(scanf(" %d %d",&L,&C), L | C){
		//~ memo.clear();
		cout << pd[L][C] << endl;
	}
	return 0;
}
