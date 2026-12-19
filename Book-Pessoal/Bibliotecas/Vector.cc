
/// LEMBRAR DE FUNÇOES DO VECTOR

///  vector<int> V;

/*
  -= assign =-

  1º posicoes dos iteradores inicial e final de uma outra sequencia para colocar no vector
  vector<int> outro; int outro = {1,2,3,4,5};
  V.assign(outro.begin(),outro.begin()+4); // V vai as 5 primeiras posicoes de 'outro'

  2º realoca/reserva N posicoes para o vector
  V.assign(N);

  3º inicializar o vector com N elementos e , todos iguais a x
  V.assign(n,x);

*/

/*
  -= at =-
  simplismente acessar um elemento do vetor , mesmo que [N]
  V.at(N);
*/

/*
  -= back =-
  retorna referencia do ultimo elmennto do vector
  V.back();
  -= front =-
  retorna referencia do primeiro elemento do vector
  V.front()
*/

/*
  -= begin =-
  returna o iterator para o inicio do vector
  V.begin()
  -= end =-
  retorna um ponteiro para o final do vector, esse final nao contem elemeno
  V.end()
  -= clear =-
  limpa todo conteudo do vector
  V.clear()
*/

/*
  -= capacity =-
  retorna o tamanho alocado atualmente pelo vector.
  esse tamanho pode ser alterador fazendo V.reserve(), reservando a capacidade que vc quiser
  V.capacity();
*/


/*
  -= erase =-
  V.erase(V.begin()+1) // apaga o segundo elemento
  V.erase(V.begin(),V.begin()+4) // apaga os 4 primeiros elementos do vector
*/

/*
 -= insert =-
 insere ANTES da posicao especificada
 V.insert(V.begin(),x); insere na posicao 0 p elemento X
*/

/*
  -= rbegin =-
  iterator que vai do ultimo elemento para frente
  V.rbegin()
  -= rend =-
  iterator que aponta para o inicio do vector, inicio que nao existe, sentinea
  V.rbegin()
*/

/*
  -= push_back =- insere no inicio
  -= pop_back =-  tira do final
  -= size =-      retorna tamanho atual
  -= swap =-      troca o conteudo dos vector's
*/

/*
  -= reverse =-
  reserva uma quantidade X de tamanho para o vector de cara, não modifica size
  V.reserve(N);

  -= resize =-
  deixa o vector com tamanho N
  V.resize(N); // deixa apenas os N primeiros elemntos
  V.resize(N,x); realoca com N, se a capacidade atual for menor que N,
                 entao ele insere novos elementos iguais a x ....
                 os N primeiros, serao os mesmo de antes
*/







