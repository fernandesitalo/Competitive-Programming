#include <bits/stdc++.h>
using namespace std;

int main(){
	
	long double b,o,i;
	
	while(scanf(" %Lf %Lf %Lf",&o,&b,&i) == 3){
	
		
		if(o == b || b == i || o == i)puts("Empate");
		else if(o < i && o < b) puts("Otavio");
		else if(i < o && i < b) puts("Ian");
		else puts("Bruno");
		
	}
	
	
	return 0;
}
