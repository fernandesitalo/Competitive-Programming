#include <bits/stdc++.h>
using namespace std;


int main(){	
	int num;
	int c,d;
	while(scanf(" %d",&num),num!= -1){
		scanf(" %d %d",&c,&d);
		num /=10;
		float D = (float) d/c;
		
		for(int i = 0 ; i < 10 ; ++i){
			
			if((i*D*10+i) - (i*10+D*i) == num){
				printf("%d\n",i);
				break;
			}
			
		}
		
	
	}


	return 0;
}
