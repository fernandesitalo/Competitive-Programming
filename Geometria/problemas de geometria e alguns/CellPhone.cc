// N 2000
// complexidade =-> n^2logn
// maior conjunto de ponto que consigo cobrir com um circulo de raio fixo R (ou pelo menos R)
// https://qph.fs.quoracdn.net/main-qimg-b48c204fec881c0b2cf77261fdae7f75
#include <cstdio>
#include <algorithm>
#include <cmath>

using namespace std;

const int MAXN = 1 << 11;
const double PI = acos( -1 );

int N, R;
int X[MAXN], Y[MAXN];
struct event {
	double angle; int kind;
	bool operator < ( const event &e ) const {
		if ( angle != e.angle ) return angle < e.angle;
			return kind > e.kind;
	}
} evts[4 * MAXN];

int sqr( int x ) { return x * x; }

double dist( int i, int j ) {
	return sqrt( sqr( X[i] - X[j] ) + sqr( Y[i] - Y[j] ) );
}

int main() {

	while (1) {
		scanf( "%d %d", &N, &R ); if ( !N && !R ) break ;
		for(int i = 0 ; i < N ; ++i){
		      scanf( "%d %d", &X[i], &Y[i] );
		      
		int ans = 1;
		for(int i = 0 ; i < N ; ++i){
			int E = 0;

			for(int j = 0 ; j < N ; ++j){
				if ( j != i && dist( i, j ) - (1e-7) <= 2 * R ) {
					
					// angulo que o ponto j e visivel para o ponto i com raio R
											double a = atan2( Y[j] - Y[i], X[j] - X[i] );		
					
					// angulo que o ponto j deixa de ser visivel para o ponto i com raio R
											double b = acos( dist( i, j ) / (2 * R) );				
					
					// GARANTIA DE QUE O PONTO VAI SER CONTADO INICIO E FIM !!!!
					// PARA SWEEP LINE RADIAL ESSA E UMA BOA PRATICA!!!
					// INICIO 		+1
					// FIM 				-1
					// INICIO+360 +1
					// FIM+360 		-1
					evts[E++] = (event){a - b, +1};
					evts[E++] = (event){a + b, -1};
					evts[E++] = (event){a - b + 2 * PI, +1};
					evts[E++] = (event){a + b + 2 * PI, -1};
				}
			}
			
				sort( evts, evts + E );
				
				int inside = 1;
				for(int j = 0 ; j < E ; ++j){
					inside += evts[j].kind;
					ans = max( ans, inside );
				}
		}
		
		printf( "It is possible to cover %d points.\n", ans );
	}

	return 0;
}
