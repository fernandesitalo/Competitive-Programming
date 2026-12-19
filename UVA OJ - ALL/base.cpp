#include <bits/stdc++.h>
using namespace std;

string msg,crip,x;
map<char,int> c;
map<char,int> s;
int tam;
int quero;


int main(){
	int qtd;
	scanf(" %d",&qtd);
	
	for(int ct=1 ; qtd >= ct ; ++ct){		
		c.clear();
		s.clear();

		cin>> msg >> crip >> x;
		
		for(int i = 0 ; crip[i] ; ++i){
			c[crip[i]] = i;
		}
		
		for(int i = 0 ; x[i] ; ++i){
			s[x[i]] = i;
		}
			
		tam = msg.size();
		int num = 0;			
		int bas = crip.size();
		
		for(int i = 0 ; tam > i ; ++i){
			num += pow(bas,tam-i-1)*c[msg[i]];			
		}
			
		tam = x.size();		
		
		string ans;
		
		int aux ;
		while(num != 0){
			aux = num%tam;
			ans += x[aux];
			num /= tam;		
		}
		
		for(int i = ans.size()-1 ; i >= 0 ; --i)
		{
			printf("%c",ans[i]);
		}printf("\n");			
	}

	return 0;
}
