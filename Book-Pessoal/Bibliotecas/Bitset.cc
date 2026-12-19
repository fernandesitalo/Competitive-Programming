
///  bitset<1000> bs;

/*
  -= any =- return true se qualquer valor do bitset esta setado
  uso:
  bs.any()

  -= none =- oposto de any,  retorna true se todos bits são 0 , caso contrario false
  uso:
  bs.none();
*/

/*
  -= count =- retorna o numero de bits que estao setados
  uso:
  cout << bs.count() << endl;
*/

/*
  -= flip =- converte os 0 em 1 e 1 em 0.... flipa tudo, troca, inverte todos bit no set
  parametro: N primeiros bits que desejo flipar, ou nada que significa todos
  uso:

  bitset<4> foo (std::string("0001"));
  cout << foo.flip(2) << '\n';     // 0101
  cout << foo.flip() << '\n';      // 1010
*/

/*
  -= to_string =- converte o bitset em string
  uso:
  bitset<4> A;     // mybits: 0000
  A.set();         // mybits: 1111
  string B = A.to_string();
  cout << "string: " << B << '\n';
*/

/*
  -= to_ulong =- // transforma o bitset em um unsigned long
  uso:

  bitset<4> A;     // foo: 0000
  A.set();         // foo: 1111

  cout << A << " valor do inteiro: " << A.to_ulong() << '\n';
*/

