/// Funcoes da biblioteca Algorithm

/*
  -= binary_search =- retorna true se o elmento foi encontrada, false contrario
  uso:
  antes de usar tem que dar o sort no vetor

  binary_search(array.begin(),array.end(),X);
  binary_search(array.begin(),array.end(),X, minhaComparação);

*/


/*
  -= next_permutation =-
  tranforma o range para a proxima permutação
  uso:

  next_permutation(array.begin(),array.end());
*/


/*
  -= merge =-
  une 2 array de forma ordenada
  uso:
  os 2 arrays precisão estar ordenados
  int A[] = {5,10,15,20,25};
  int B[] = {50,40,30,20,10};
  vector<int> v(10); // lugar onde vou colocar a uniao dos arrays

  sort (A,A+5);
  sort (B,B+5);
  merge (A,A+5,B,B+5,v.begin());
  o vector v contem: 5 10 10 15 20 20 25 30 40 50

*/


/*
 -= set_diference =-
 retorna a diferenca de 2 array, isto é, elemntos que estao no primeiro mas
  nao estao no segundo
 uso:
  int A[] = {5,10,15,20,25};
  int B[] = {50,40,30,20,10};
  vector<int> v(10); // 0 0 0 0 0 0 0 0 0  // lugar onde vou colocar a diferença

  sort (A,A+5);     //  5 10 15 20 25
  sort (B,B+5);   // 10 20 30 40 50

  std::vector<int>::iterator it = set_difference (A, A+5, B, B+5, v.begin());
                                               //  5 15 25  0  0  0  0  0  0  0
  v.resize(it-v.begin());                      //  5 15 25
*/

/*
 -= set_intersection =-
 retorna a interseção de 2 array, isto é, elemntos que estao em ambos arrays
 uso:
  int A[] = {5,10,15,20,25};
  int B[] = {50,40,30,20,10};
  vector<int> v(10); // 0 0 0 0 0 0 0 0 0  // lugar onde vou colocar a diferença

  sort (A,A+5);     //  5 10 15 20 25
  sort (B,B+5);   // 10 20 30 40 50

  vector<int>::iterator it=std::set_intersection (A, A+5, B, B+5, v.begin());
                                               // 10 20 0  0  0  0  0  0  0  0
  v.resize(it-v.begin());                      // 10 20
*/


/*
 -= set_union =-
 retorna a uniao de 2 array, isto é, todos elementos com repeticao
 uso:
  int A[] = {5,10,15,20,25};
  int B[] = {50,40,30,20,10};
  vector<int> v(10); // 0 0 0 0 0 0 0 0 0  // lugar onde vou colocar a diferença

  sort (A,A+5);     //  5 10 15 20 25
  sort (B,B+5);   // 10 20 30 40 50

  vector<int>::iterator it=std::set_union (A, A+5, B, B+5, v.begin());
                                               // 5 10 15 20 25 30 40 50  0  0
  v.resize(it-v.begin());                      // 5 10 15 20 25 30 40 50
*/

/*
  it = upper_bound(v.begin(),v.end(),x); // Um iterador para a posição limite superior
                                      // para x no array. retorna end() se nao encontrar
  posicao no array = (it - v.begin()); // aritmetica de ponteiros

  it = lower_bound(v.begin(),v.end(),x); // um iterator para a posicao limite inferior
                                      // para x no array. retona end() se nao encontrar
  poiscao no array = (it - v.begin());
*/

/*
 -= unique =- deixa o vector com elementos sem repeticao
 uso:

  int myints[] = {10,20,20,20,30,30,20,20,10};           // 10 20 20 20 30 30 20 20 10
  std::vector<int> myvector (myints,myints+9);

  // using default comparison:
  std::vector<int>::iterator it;
  it = std::unique (myvector.begin(), myvector.end());   // 10 20 30 20 10 ?  ?  ?  ?
                                                         //                ^
  myvector.resize( std::distance(myvector.begin(),it) ); // 10 20 30 20 10
  // using predicate comparison:
  std::unique (myvector.begin(), myvector.end(), myfunction);   // (no changes)

  bool myfunction (int i, int j) {
    return (i==j);
  }

*/
