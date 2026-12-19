
// rotaciona 90 graus anti horario
pt rotate_90(pt p, pt ori){
  lf xx = ori.y - p.y;
  lf yy = p.x - ori.x;
  return pt(o.x+xx,o.y+yy);
}

/*
  verificar corretamente se um 	QUADRADO É UM QUADRADO dado 4 pts:
  para um ponto a,fazendo este como origem, existes outros 2 pontos (b e c)
  que dot((b-a),(c -a)) == 0, isso implica que o angulo entre esses vetores é 90
  dps... verificar se os 4 lados tem mesma medida */

lf operator * (const pt p) const{ return x*p.x+y*p.y; } // sobrecarga pt

bool isrectangle(vector<pt> & p){ // jeito raiz sem erro
  for(int i = 0 ; i < 4 ; ++i){
    bool is = false;
    if((p[(i+1)%4]-p[i])*(p[(i+2)%4]-p[i]) == 0) is = true;
    if((p[(i+1)%4]-p[i])*(p[(i+3)%4]-p[i]) == 0) is = true;
    if((p[(i+3)%4]-p[i])*(p[(i+2)%4]-p[i]) == 0) is = true;
    if(is == false || dist(p[i],p[(i+1)%4]) <= 0) return false;
  }
  return true;
}

bool issquare(vector<pt> &p){	// jeito raiz sem erro
  if(!isrectangle(p)) return false;
  vector<ll> v;
  for(int i = 0 ; i < 4 ; ++i)
  for(int j = i+1 ; j < 4 ; ++j){
    v.pb(dist(p[i],p[j]));
  }
  sort(v.begin(),v.end());
  return v[0] && v[0] == v[3] && v[4] == v[5];
}
////////////////////////////////////////////////////////////


/// DICAS GEOMETRIA
// ordenar pelo coef angular/ atan2(y,x) .: lines iguais juntas
// abrir formulas ou reduzi-las
// escrever todas informações que a questao lhe dá, as implicitas principalmente
// USAR SEMPRE O PRODUTO VETORIAL (DETERMINANTE) QNDO POSSIVEL
// funcao fmod -> mod para lf...
// modulo e o mesmo que norma
// norma2 e a norma sem a raiz
// DEU PRA USAR LONG LONG, entao USA!! PRA EVITAR ERRO DE PRECISÃO

// sempre usar long double, EPS = 1e-9
// deu ruim? passar para double com EPS = 1e-9
// deu ruim dnv ? aumentar ESP


/* tentar INVERTER O PROBLEMA 
ex: dados as arvores(x,y), onde x>0 && y>0, quero saber o numero de 
quantidades de arvores visiveis ao longo do eixo x.

	ao invez de fazer isso, bruto... e mais facil ver da sseguinte forma:
	* nao vamos olhar do eixo x, mas sim das arvores! e vamos fazer a seguinte pergunta:
	* "no ponto Ai, quantas arvores NAO vejo?!"
	
	para cada ponto Ai, existe um outro ponto Aj (Ai.y > Aj.y) que o
	impede de "enxergar" uma coordenada x.
	Logo, para cada ponto que nao pode enxergar x,
	vamos aumentar x em 1, pois apartir de x, nao vejo Ai....
	
	ao final temos que o numero de quantidades visiveis equivale ao 
	numero de arvores nao visiveis
	considerar que sempre existe um ponto que vejo todo mundo
	 
*/




/*
	"Quantos pontos INTEIROS existem em um vetor (x,y) de cordenadas inteiras?
	.: inicio e fim do vetor sao de coordenadas inteiras, logo passa por pelo menos
	dois pontos inteiros
	resposta : gcd(max(-x,x),max(-y,y)) + 1 é a quantidade de pontos inteiros neste vetor
	>> ver geometricamente no plano : geogebra
*/


/*	
	Desejo saber a area de um poligono convexo de um vertice a um outro vertice qualquer
	Resposta : triangularizacao + soma acumulada das areas triangularizadas ate o vertice i
	query : vertice l e r
	resposta query : (sumac[r]-sumac[l]) - cross(0,l,r);
	// inclusao e exclusao
*/


/////////////// FUNCAO ATAN2 //////////////
/*
 primeiro y , segundo x
    |
    |
    |
    |. . . P(x,y)   atan2(y,x) = angulo formado pelo pt P em relacao ao eixo x
    |   /.
    |  / .
    | /  .
    |/)  .
    --------------------

    // pq é melhor //
  atan2 difere nos 4 quadrante .: retorna angulos em rad de -pi a pi

		IMPORTANTE:
		* atan2 retorna "angulo" em radianos negativo, como resolver:
		th = atan2(y,x)
		if(0 > th) th += 2*pi;

     - a funcao atan retorna angulos somente entre PI/2 a -PI/2

  atan2(1,1) = 0.785398
  atan2(1,1)*180.0/M_PI = 45;

  se tenho 2 pts A e B, posso fazer o vetor deles, A - B, sendo A o mais alto!
  usar o vetor que tem origem em (0,0) e descobrir o angulo que existe entre esses dois pts
  o angulo vai de 0 graus ate o pt ... dá a volta na circunferencia mesmo....
  ... ou é so imaginar que o pt B é origem...


************ TRIGONOMETRICAS *************

sin (theta) = catetoOposto/Hipotenusa
cos (theta) = catetoAdjacente/Hipotenusa
tan (theta) = catetoOposto/catetoAdjacente

Dominio das funções C++
asin  :  interval [-pi/2,+pi/2] radians.
acos  :  interval [0,pi] radians.
atan  :  interval [-pi/2,+pi/2] radians.
atan2 :  interval [-pi,+pi] radians.


>>>> funcoes trigonometricas que envolvem angulos só funcionam em radianos <<<<

            ^
           /|\
          / |Ĉ\
    (b)  /  |  \    (a)
        /   |h  \
       /    |    \
      /Â____|____B\

          (c)

Area = base*altura* 0.5

area triangulo = (c*altura)/2

      * altura = sen(Â)*b, hipot = b
      * AreaTriangulo = (c*b*sin(A))/2
      * Dá pra isolar sin(A) = 2*Area/(c*b)


*** RELACOES METRICAS NO TRIANGULO RETANGULO ***
.... baseadas em pitagoras e semelhança de triangulos

                      A
                      *
                     *|  *
               (c)  * |     *    (b)
                   *  |(h)     *
                  *   |           *
                 *    |              *
              B * * * H * * * * * * *  *   C
                '-(n)-''------(m)------'
                '-------(a)------------'

>> os triangulos  ABC~ABH~AHC são SEMELHANTES .:
    c/h = b/m = a/b

concluimos que:

*** como c/h = cn    entao:   >>  b^2 = a*n
*** como h/n = m/n   entao:   >>  h^2 = m*n
*** pitagoras   a^2 = b^2 + c^2

>>> 5 RELACOES METRICAS NO TRIANGULO RETANGULO <<<<

  1. b^2 = a*m

  2. a*h = b*c

  3. c^2 = a*n

  4. h^2 = m*n

  5. a^2 = b^2 + c^2

>>>> LEI DOS SENOS <<<<
DIZ QUE:

  a/sen(Â) = b/sen(B) = c/sen(Ĉ)


>>> LEI DOS COSSENOS <<<<

  a^2 = b^2 + c^2 - 2*b*c*cos(Â)

  b^2 = a^2 + c^2 - 2*a*c*cos(B)

  c^2 = b^2 + a^2 - 2*b*a*cos(Ĉ)

  "SE VC TEM OS 3 LADOS DO TRIANGULO E QUER ACHAR A AREA...."
  ANGULO Ĉ = ACOS((c^2- b^2 - a^2)/(-2*b*c))
  * tendo o angulo, usa-se as relacoes trigonometricas para achar a area


            ^
           /|\
          / |Ĉ\
    (b)  /  |  \    (a)
        /   |h  \
       /    |    \
      /Â____|____B\

          (c)

Area = b*c*sen(Â)/2;

Area = a*c*sen(B)/2;

Area = a*b*sen(Ĉ)/2;

:::	
:::
***************** DICAS *********************

  checar se um pt P esta dentro do triangulo ABC

  area(A,B,C) == area(A,C,P) + area(A,B,P) + area(C,B,P);

  ou

  fazer um poligono convexo de 3 lados...
  usar a funcao....

  ou

  usar produto vetorial .. escolher 2 lados e verificar se o pt esta entre eles
  escolher outros 2 lados e verificar se o pt esta entre eles
  pegar os 2 lados restantes e verificar se esta entre eles


:::
:::
***************** CROSS *******************

  >> PRODUTO VETORIAL <<   (ou cross ou determinante)

  DEF.: EH O DETERMINANTE DOS ptS FORNECIDOS

  O QUE SIGNIFICA ? REPRESENTA A AREA DO PARALELOGRAMO FORMADO PELO DOS ptS/VETORES

  SE É 0 ? OS ptS SAO COLINEARES!!!!
  SE É < 0 ? ENTAO eh CW (sentido horario - lado direito)
  se É > 0 ? ENTAO eh CCW  (sentido anti horario - lado esquerdo)
:::


										DIREITA DA RETA ab
										* CROSS > 0 ,POSITIVO!

--inicio--- pt(a) ---------------------- pt(b) --fim-- (COLINEAR CROSS == 0)

									ESQUERDA DA RETA ab
									* CROSS < 0, NEGATIVO


:::
:::
************** DOT **************
  PROPRIEDADES PRODUTO ESCALAR (DOT)
    - projeçao de um vetor em outro

  vetor u;
  vetor v;

  u . v = norma(u)*norma(v)*cos(angle(uov));

  u.v > 0 .: angulo AGUDO (0 a 90 graus)
  u.v < 0 .: angulo OBTUSO (91 a 180 graus)
  u.v = 0 .: angulo reto (90 graus)

  sinal do cosseno:
  1ºQ +
  2ºQ -
  3ºQ -
  4ºQ +

** se tenho u,v e u.v consigo achar theta, com acos(theta)
:::
*/
