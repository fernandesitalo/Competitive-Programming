#include <bits/stdc++.h>
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree< int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update > ordered_set;
//  functions : all of set
// 'order_of_key( chave )' - retorna a posicao da chave
// 'find_by_order( posicao )' - retorna o elemento dessa posicao
// indexa da posicao zero!!!!!!!!!!!!

int main(){

  ordered_set os;
  os.insert(1); // pos 0
  os.insert(2); // pos 1
  os.insert(3); // pos 2
  os.insert(4); // pos 3
  os.insert(5); // pos 4
  os.insert(6); // pos 5
  cout << os.order_of_key(5) << '\n';
  cout << *os.find_by_order(5) << '\n';

  return 0;
}




