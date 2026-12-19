/* URI JUDGE _ ATAQUE PROGAMADO 1792
 * 		
 * SOLUCAO: IDEIA DE TOPOLOGICAL SORT. PRIMEIRO GUARDAR O GRAU DE ENTRADA
 * DE CADA VERTICE, ASSIM COMO REFENS E INIMIGOS DE CADA VERTICE...
 * 
 * FAZER UM BFS QUE COMECA COM TODOS VERTICES QUE TEM GRAU DE ENTRADA IGUAL
 * A ZERO, POIS ESTES NAO ESTAO SENDO VIGIADOS POR NENHUM OUTRO POSTO
 * (OU VERTICE). COLOCAR EM UMA PRIORITY_QUEUE(PQ), OBDECENDO A SEGUINTE ORDENACAO 
 * POR ORDEM DECRESCENTE (QTD_INIMIGOS , QTD_REFENS , VERTICE), ASSIM, QUANDO
 * PEGAMOS O TOP DA PQ, TEMOS CERTEZA DE QUE E A MELHO OPCAO.
 * 
 * DEPOIS DE INSERIDOS NA PQ, VAMOS COMECAR AS ITERACOES, E A CADA INICIO DE UMA 
 * ITERACAO IREMOS PEGAR UM VERTICE, ENTAO VAMOS VERIFICAR A CONDICAO QUE A QUESTAO DÁ
 * SE O NUMERO DE INIMIGOS É MENOR QUE A QUANTIDADE ATUAL DE SOLDADOS, SE A
 * CONDICAO FOR SATISFEITA, ENTAO ATUALIZAMOS A QUANTIDADE DE SOLDADOS ATUAIS
 * CASO CONTRARIO, PARAMOS AS ITERACOES
 * 
 */



#include <bits/stdc++.h>
using namespace std;
#define MAXN 10001
typedef vector<int> vi;
typedef pair<int,int> ii;
typedef pair<ii,int> iii;

int grauentrada[MAXN];	// GRAU DE ENTRADA DO VERTICE 'I'
int inimigos[MAXN]; 	// QUANTIDADE DE INIMIGOS NO VERTICE 'I'
int refens[MAXN];		// QUANTIDADE DE SOLDADOS REFENS NO VERTICE 'I'
int soldados; 			// QUANTIDADE DE SOLDADOS ATUAIS
int N,M;				// VAR. GLOBAIS
vector<vi> G;			// GRAFO


bool Funcao(){
	
	priority_queue<iii,vector<iii>,greater<iii> > pq; // < inimigos,refens,vertice>
	
	for(int i = 0 ; i < N ; ++i)
		if(grauentrada[i] == 0) pq.push(iii(ii(inimigos[i],refens[i]),i)); /// TODOS VERTICES QUE NAO ESTAO SENDO VIGIADOS
		
	int cnt = 0;	
	
	while(!pq.empty()){
		
		int inimigos_u 	= pq.top().first.first;
		int refens_u 	= pq.top().first.second;
		int u			= pq.top().second;
		
		pq.pop();
		
		if(inimigos_u >= soldados) break;
		
		soldados += refens_u; 
		
		for(int i = 0 ; i < (int) G[u].size() ; ++i){
			
			int v = G[u][i];
			
			if(--grauentrada[v] == 0){
				pq.push(iii(ii(inimigos[v],refens[v]),v));
			}			
		}
		cnt++;
	}
	
	return (cnt == N);
}




int main(){
	
	//freopen("in","r",stdin);
	
	// N-> NUMERO DE VERTICES(POSTOS)
	// M-> NUMERO DE ARESTAS (VERTICES QUE VIGIAM OUTROS VERTICES)	
	
	while(scanf(" %d %d %d",&N,&M,&soldados),N|M|soldados){
		
		G.assign( N+1 ,vi());
		
		for(int i = 0 ; i < N ; ++i) scanf(" %d",inimigos+i);
	
		for(int i = 0 ; i < N ; ++i) scanf(" %d",refens+i),grauentrada[i] = 0;		
		
		int u,v;
		
		while(M--){
			scanf(" %d %d",&u,&v);
			grauentrada[v-1]++; 			/// GRAU DE ENTRADA
			G[u-1].push_back(v-1); 			/// ARESTA(VERTICE U VIGIA VERTICE V)
		}
		
		puts(Funcao()?"possivel":"impossivel");
	
	}


	return 0;
}
