#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9
#define pb push_back
#define PI (2.*acos(0))
const double pi = acos(-1.0);
#define DEG_to_RAD(theta_) (pi*theta_/180.0)
#define RAD_to_DEG(rad_) (rad_*180.0/pi)
const double INF = 1e50;
typedef long long ll;
typedef long double lf;


/// SOBRECARGA MAP E SET COM MELHOR PRECISAO...
set<lf,bool(*)(const lf&,const lf&)> temp([&](const lf & a,const lf & b){
	return (b > a+EPS);}); 
	
map<lf,int,bool(*)(const lf &,const lf &) > mp([&](const lf &a, const lf &b){
	return b > a+EPS;});
///


/*
	a-b > EPS --->    a >= EPS+b .: a maior que b
	b-a > EPS --->    b >= EPS+a .: b maior que a
*/

// 1   ->  x > y
// 0   ->  x = y
// -1  ->  x < y
inline int cmp(lf x,lf y = 0){
  return (x <= y + EPS) ? (x+EPS < y) ? -1 : 0 : 1;
}

// template<class type>
struct pt{
  lf x,y;
  pt(): x(0),y(0){}
  pt(lf x, lf y):x(x),y(y){}
  bool operator < (const pt other) const {
    if(fabs( x- other.x ) > EPS) return x < other.x; // x != x.other
    return y < other.y;     // x == x.other
  }
  bool operator == (const pt other) const {
    return (fabs(x-other.x) < EPS && (fabs(y-other.y)) < EPS);
  }
  bool operator != (const pt other) const {
    return (fabs(x-other.x) > EPS || (fabs(y-other.y)) > EPS);
  }
  pt operator - (const pt other) const{ return pt(x-other.x,y-other.y); }
  pt operator + (const pt other) const{ return pt(x+other.x,y+other.y); }
  pt operator * (lf k){ return pt(x * k, y * k); }
	pt operator / (lf k){ return pt(x / k, y / k); }
};

// distancia euclidiana
lf dist(pt p1,pt p2){  return hypot(p1.x - p2.x,p1.y-p2.y); }

// distancia euclidiana^2
lf dist2(pt p1,pt p2){   return (p1.x-p2.x)*(p1.x-p2.x)+ (p1.y-p2.y)*(p1.y-p2.y);}

// rotacionar o pt p theta graus no sentido ANTIHORARIO origem(0,0)
// theta em radianos
pt rotate(pt p, lf theta){
  return pt(p.x*cos(theta) - p.y*sin(theta),p.x*sin(theta) + p.y*cos(theta));
}

//gira b em torno de a por theta radianos
pt rotate(pt a, pt b, lf theta){
  return a + rotate(b-a, theta);
}

//reflete c em torno de a->b
pt reflect(pt a, pt b, pt c){
	lf theta = angle(a, b, c);
	return rotate(c-a, -2.0*theta) + a;
}

///  ***************** OPERACOES COM VETORES *******************
// fazer um vetor : final - inicio

// norma com raiz
lf norma(pt p){ return hypot(p.x,p.y);}

// modulo sem raiz ^2
lf norma2(pt p){ return p.x*p.x+p.y*p.y; }

// produto escalar, vetor A * vetor B
lf dot(pt va,pt vb){ return (va.x*vb.x + va.y*vb.y); }

// multiplicar um scalar s pelo vetor vt
pt scale(pt vt, lf s){ return pt(vt.x*s,vt.y*s); }

// ponto p passa a ser origem do vetor vt
pt translate(pt p, pt vt){ return pt(p.x+vt.x,p.y+vt.y); }

// produto vetorial
lf cross(pt a, pt b, pt p){ 
	return (a.y*p.x)+(a.x*b.y)+(b.x*p.y)-(a.x*p.y)-(b.y*p.x)-(a.y*b.x); 
}

lf cross(pt a,pt b){ return a.x*b.y - a.y*b.x; }

/// **************************** ORIENTACAO **************************

// orientacao do vetor a e b
inline int orientacao(pt a, pt b){
  ll c = cross(a,b); // a.x*b.y-a.y*b.x;
  if(c == 0) return 0;
  return c < 0 ? 1 : -1;
}

// 0  -> os pts sao colineares
// 1  -> o pt p esta a direita da reta ab
// -1 -> o pt p esta a esquerda da reta ab
// importante!!! pt p primeiro, depois a line (inicio-fim)
inline int orientacao(pt p, pt a, pt b){
  lf det = ((-(p.x*b.y) - (b.x*a.y) -(a.x*p.y)) + (p.y*b.x) + (a.y*p.x) + (b.y*a.x));
  // lf det = cross(b-p,c-p);
  return fabs(det) < EPS ? 0 : det > 0 ? 1 : -1 ;
}

// ponto p , linha ab (a-> inicio, b-> final)
//  cross(p,a,b) == cross(a-p,b-p) 
//  cross(a,b,p) == cross(a-p,b-p) == cross(p-a,p-b)

// diz somente esquerda ou direita/colinear
// true se p esta a direita da linha p-q
bool ccw(pt p, pt q, pt r){   return (cross(q-p,r-p) > 0);  }// cp3

/// ********************* operacoes 'soltas' **********************

// area TRIANGULO com sinal
lf signed_area(pt a, pt b, pt c){ return cross((a-c),(b-c))/2.0; }

/// ****************** OPERACOES COM LINHA ***************
struct line{
  lf a,b,c;
  line(pt p1, pt p2){
    if(fabs(p1.x-p2.x) < EPS){
      a = 1.0 , b = 0.0 ,c = -p1.x;
    }else{
      a = -(lf)(p1.y-p2.y)/(p1.x-p2.x);
      b = 1.0;
      c = -(lf)(a*p1.x) - p1.y;
    }
  }
  line(){}
};

// convert point and gradient/slope to line
void pointSlopeToLine(pt p, lf m, line &l) { // CP3
	l.a = -m; // always -m
	l.b = 1; // always 1
	l.c = -((l.a * p.x) + (l.b * p.y)); 
}

//  linhas paralelas
bool Parallel(line l1,line l2)
{return (fabs(l1.a-l2.a) < EPS) && fabs(l1.b-l2.b) < EPS; }

// linhas iguais
bool Same(line l1, line l2)
{ return Parallel(l1,l2) && (fabs(l1.c-l2.c) < EPS); }

//interseccao entre as retas l1 e l2 , guarda em inter
bool Intersect(line l1,line l2,intert &inter){
  if(Parallel(l1,l2)) return false;
  inter.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);
  if(fabs(l1.b) > EPS) inter.y = -(l1.a * inter.x + l1.c);
  else                 inter.y = -(l2.a * inter.x + l2.c);
  return true;
}

//interseccao entre as retas a-b e c-d , guarda em inter
bool Intersect2(pt a, pt b, pt c, pt d, pt& inter){
  lf det = cross(b-a, d-c);
  if(fabs(det) < EPS){
      if( fabs(signed_area(a, b, c) ) < EPS){
          inter = pt(INF, INF);
          return true; //retas coincidentes
      }
      return false; //retas paralelas
  }
  //retas concorrentes
  lf ua = ( cross(d-c, a-c) )/det; //parametros (pode ser importante)
  // lf ub = ( cross(b-a, a-c) )/det;
  inter = a + (b-a)*ua;
  return true;
}

// interseccao das linhas l1 e l2, guarda em inter
bool Intersect3(line l1,line l2, pt & inter){
  if(Parallel(l1,l2)) return false;
  inter.x = cross(pt(-l1.c,l1.b),pt(-l2.c,l2.b))/cross(pt(l1.a,l1.b),pt(l2.a,l2.b));
  inter.y = cross(pt(l1.a,-l1.c),pt(l2.a,-l2.c))/cross(pt(l1.a,l1.b),pt(l2.a,l2.b));
  return true;
}

// line perpendicular a l, que passa pelo pt p
void lineperpendicular(line l, pt p, line &l1){
  // l => ax+by+c = 0
  if(fabs(l.a) < EPS){ // l é horizontal
    l1.a = 1.0;
    l1.b = 0.0;
    l1.c = -p.x;
    return;
  }
  l1.a = -l.b/l.a;
  l1.b = 1.0;
  l1.c = (lf) - p.y + (l.b*p.x)/l.a;
}

/// ******************* OPERACOES COM SEGMENTOS *****************

//verifica se o ponto c se encontra no segmento ab
bool point_and_seg(pt a,pt b, pt c){ // o ponto p esta no segmento ab ?
  if( cross(a, b, c) != 0 ) return false;
  return in_box(a, b, c);
}

// ********** Interseccao de Segmentos com segmentos e com linhas ********
bool entre(pt l, pt p, pt r){return point_and_seg(l,r,p);}
bool IntersecaoDeSegmentos(pt p1,pt q1,pt p2, pt q2){
  //~ int o1 = ori(p2,p1,q1);
  //~ int o2 = ori(q2,p1,q1);
  //~ int o3 = ori(p1,p2,q2);
  //~ int o4 = ori(q1,p2,q2);
  // ou
  int o1 = orientacao(q1-p1,p2-p1);
  int o2 = orientacao(q1-p1,q2-p1);
  int o3 = orientacao(q2-p2,p1-p2);
  int o4 = orientacao(q2-p2,q1-p2);

  // caso geral
  if (o1 != o2 && o3 != o4)
      return true;

  // p1, q1 e p2 sao colinear e p2 não esta no segmento p1q1
  if (o1 == 0 && entre(p2, p1, q1)) return true;

  // p1, q1 e p2 sao colinear e q2 não esta no segmento p1q1
  if (o2 == 0 && entre(q2,p1, q1)) return true;

  // p2, q2 e p1 sao colinear e p1 não esta no segmento p2q2
  if (o3 == 0 && entre(p1,p2, q2)) return true;

  // p2, q2 e q1 sao colinear e q1 não esta no segmento p2q2
  if (o4 == 0 && entre(q1, p2, q2)) return true;

  return false;
}

//testa se exsite interseccao entre os dois segmentos
bool intersect_seg(pt a, pt b, pt c, pt d, pt& inter){
    if( !intersect(a, b, c, d, inter) ) return false; //segmentos paralelos
    if( inter == pt(INF, INF) )
        return in_box(a, b, min(c, d)) || in_box(c, d, min(a, b)); //segmentos sobrepostos
    return in_box(a, b, inter) && in_box(c, d, inter); //segmentos concorrentes
}

// line segment p-q intersect with line A-B.
pt lineIntersectSeg(pt p,pt q,pt A,pt B) {
  // coeficientes da line
  lf a = B.y - A.y;
  lf b = A.x - B.x;
  lf c = B.x * A.y - A.x * B.y;

  // substitui o pt na lina
  lf u = fabs(a * p.x + b * p.y + c);
  lf v = fabs(a * q.x + b * q.y + c);

  // faz pt
  return pt( (p.x * v + q.x * u) / (u+v), (p.y * v + q.y * u) / (u+v));
}

// ************* DISTANCIA MINIMA PT ATE UMA LINHA ****************
// distancia minima de um pt a uma line
// o ponto mais proximo e o 'c' que pertence a linha ab
lf distToline(pt p, pt a, pt b,pt &c){              // mesma da closest_point
  pt ap = p-a;
  pt ab = b-a;
  lf u = dot(ap,ab) / norma2(ab);
  c = translate(a,scale(ab,u));
  return dist(p,c);
}

//determina o ponto mais proximo de c na reta ab
pt closest_point(pt a, pt b,pt c){//_ ufg              // mesma que a distToline
  //se colinares
  if( fabs( signed_area(a, b, c) ) < EPS) return c;
  pt dir = b-a;
  return a + ( dir*dot(dir, c-a)/norma2(dir) );
}


// *************** DISTANCIA PT SEGMENTO ****************

// distancia do pt p ao segmento ab
// o ponto mais proximo e o 'c' que pertence ao segmento ab
lf distPtSegment(pt p, pt a, pt b, pt &c){   
  pt ap = p-a;
  pt ab = b-a;
  lf u = dot(ap,ab)/norma2(ab);
  if(u < 0.0){
    c = pt(a.x,a.y);
    return dist(p,a);
  }
  if(u > 1.0){
    c = pt(b.x,b.y);
    return dist(p,b);
  }
  return distToline(p,a,b,c);
}
// r é pt | p e q é um segmento
lf DistPtSeg(pt r, pt p, pt q){
  pt A = r-p;
  pt B = r-q;
  pt C = p-q;

  lf a = norma2(A);
  lf b = norma2(B);
  lf c = norma2(C);

  // não forma triangulo .: a é mais perto de C
  if (cmp(b, a+c) >= 0) return sqrt(a);

  // não forma triangulo .: b é mais perto de C
  if (cmp(a, b+c) >= 0) return sqrt(b);

  return fabs(det2pts(A,B))/sqrt(c); // altura do triangulo formado....
  // relacoes no triangulo retangulo
}

//determina o ponto mais proximo de p no segmento ab
pt closest_point_seg(pt a, pt b, pt c){ // ufg      // mesma que distPtSeg
    if( fabs( signed_area(a, b, c) ) < EPS) return c;
    pt close = closest_point(a, b, c);
    if( in_box(a, b, close) ) return close;
    return dist(a, c) < dist(b, c) ? a : b;
}
///*********************  OPERACOES COM ANGULOS *********************

//retorna o angulo entre os vetores a->b e a->c
//angulo com sinal
lf Angle(pt a, pt b, pt c){
    pt va = b-a, v = c-a;
    //va.normalize(); **nao parece ser necessario
    pt vb(-va.y, va.x);
    return atan2( dot(v, vb), dot(v, va) );
}

//retorna o angulo entre os vetorre a->b e a->c
//angulo sem sinal
lf Angle_2(pt a, pt b, pt c){
    pt va = b-a, vb = c-a;
    return acos(dot(va, vb) / (norma(va) * norma(vb)));
}

// angulo AOB
lf Angle(pt a, pt o, pt b){
  pt oa = a-o;
  pt ob = b-o;
  return acos(dot(oa,ob)/sqrt(norma2(oa)*norma2(ob)));
}

//Lei dos cossenos determina - o angulo A
lf angle(lf a, lf b, lf c){
    return acos( (b*b + c*c - a*a)/(2.0*b*c) );
}

/// ************** FUNCOES COM TRIANGULOS ********************

// inside triangle raiz
// retorna true  se p estra entre ac e ab
bool in_box(pt a, pt b, pt c){
    return ( cmp(c.x, min(a.x, b.x)) >= 0 && cmp(c.x, max(a.x, b.x)) <= 0
        &&   cmp(c.y, min(a.y, b.y)) >= 0 && cmp(c.y, max(a.y, b.y)) <= 0 );
}

inline int orientacao(pt p, pt a, pt b){
  ll det = ((-(p.x*b.y) - (b.x*a.y) -(a.x*p.y)) + (p.y*b.x) + (a.y*p.x) + (b.y*a.x));
  return det == 0 ? 0 : det > 0 ? 1 : -1 ;
}
inline bool insideTriangle(pt p,pt a, pt b, pt c){ // funcao boa
	if(orientacao(b,a,p)!= orientacao(c,a,p) && orientacao(a,c,p) != orientacao(b,c,p)) return true;
	// BORDA DENTRO!!!!!!!!!!!!!!!!!!!!!!!!! se borda for fora, tira esses 3 if's
	if(orientacao(a,b,p) == 0) return in_box(a,b,p);
	if(orientacao(a,c,p) == 0) return in_box(a,c,p);
	if(orientacao(b,c,p) == 0) return in_box(b,c,p);
	return false;
}
///////////


double triangle_area(pt a, pt b, pt c){
    return fabs(signed_area(a, b, c));
}

//Encontro das alturas
bool hcenter(pt a, pt b, pt c, pt& hc){
    if( !cmp(triangle_area(a, b, c)) ) return false;
    pt p1 = closest_point(b, c, a);
    pt p2 = closest_point(a, c, b);
    intersect(a, p1, b, p2, hc);
    return true;
}

//altura de a para a linha bc
double height(pt a, pt b, pt c){
  return 2.0*triangle_area(a, b, c)/dist(b, c);
}

//Encontro das bissetrizes
bool bcenter(pt a, pt b, pt c, pt& bc){
  if( !cmp(triangle_area(a, b, c)) ) return false;
  double s1 = dist(b, c), s2 = dist(a, c), s3 = dist(a, b);
  double rt1 = s2/(s2 + s3), rt2 = s1/(s1 + s3);
  pt p1 = b*rt1 + c*(1.0 - rt1);
  pt p2 = a*rt2 + c*(1.0 - rt2);
  return intersect(a, p1, b, p2, bc);
}

// verifica se o pt P esta dentro triangulo ABC
bool dentroTriangulo(pt P,pt A,pt B,pt C){
  lf area = fabs(cross(A,B,C))/2.0;
  lf area1 = fabs(cross(P,A,B))/2.0;
  lf area2 = fabs(cross(P,A,C))/2.0;
  lf area3 = fabs(cross(P,C,B))/2.0;
  return fabs(area - (area1+area2+area3)) < EPS;
}


// dado as 3 medianas do triangulo, dá pra calcular sua area
lf Area(lf mediana1, lf mediana2,lf mediana3){
  lf sm = (mediana1+mediana2+mediana3)/2.0;
  lf temp = sm * (sm-mediana1)*(sm-mediana2)*(sm-mediana3);
  if(0 >= temp) return -1; // nao da pra calcular a area com as medianas fornecidas
  else          return 4.0*sqrt(temp)/3.0;
}

// l1 - lado1, l2 - lado2, l3 - lado3
bool ValidaTriangulo(lf l1,lf l2,lf l3){ // condicao de existencia do triangulo
  return cmp(l1 , abs(l3-l2) > 0 && cmp((l3+l2) , l1) > 0 &&
    cmp(l2 , abs(l1-l3)) > 0 && cmp((l1+l3) , l2) > 0 &&
    cmp(l3 , abs(l2-l1)) > 0 && cmp((l2+l1) , l3)) > 0;
    // ou (a < b+c && b < a+c && c < a+b)
}

// Raio Do Maior Circulo Dentro Do Triangulo
lf rInCircle(lf ab, lf bc, lf ca){ // lados do triangulo valido
  lf sp = (ab+bc+ca)/2.0; // semi perimetro
  lf area = sqrt(sp*(sp-ab)*(sp-bc)*(sp-ca));
  return area/(0.5*sp*2.0);
}

// centro e raio do Maior circulo que esta dentro do triangulo dado
// circulo INSCRITO em um tringulo
// 0 se o trinagulo é degenegado
// 1 se deu certo
int inCircle(pt p1,pt p2, pt p3, pt & ctr , lf & r){
  r = rInCircle(dist(p1,p2),dist(p2,p3),dist(p3,p4));
  if(fabs(r) < EPS) return 0; // triangulo degenerado

  lf ratio = dist(p1,p2) / dist(p1,p3);
  pt p = translate(p2,scale(p3-p2,ratio/(1.+ratio)));
  line l1(p1,p);

  ratio = dist(p2,p1)/dist(p2,p3);
  p = translate(p1,scale(p3-p1),ratio/(1.+ratio));
  line l2(p2,p);
  intersect1(l1,l2,ctr);
  return 1;
}

// Raio Do Menor Circulo que contem o triangulo fornecido
// circulo circunscrito no triangulo
lf rCircumCicle(lf ab, lf bc, lf ca){ // lados triangulo valido
  lf sp = (ab+bc+ca)/2.0; // semi perimetro
  lf area = sqrt(sp*(sp-ab)*(sp-bc)*(sp-ca));
  return ab*bc*ca/(4.0*area);
}

//Centro do circulo circunscrito em um triangulo
bool InCircumCicle(pt a, pt b, pt c, pt& cc){
    if( !cmp(triangle_area(a, b, c)) ) return false;
    pt r1 = (b + c)*0.5;
    pt r2 = (a + c)*0.5;
    pt s1(r1.x - (c.y - b.y), r1.y + (c.x - b.x));
    pt s2(r2.x - (c.y - a.y), r2.y + (c.x - a.x));
    return intersect(r1, s1, r2, s2, cc);
}

/// ****************** FUNÇÕES COM CIRCUNFERENCIAS *****************
// retorna os dois pontos que sao tangentes a circunferencia (c,r)
// a partir do ponto p
pair<pt, pt> getTangentPoint(pt c, lf r, pt p) { 
	lf d1 = dist(p, c), theta = asin( r/d1 );
	pt p1 = rotate(c-p,-theta);
	pt p2 = rotate(c-p,theta);
	p1 = p1*(sqrt(d1*d1-r*r)/d1)+p;
	p2 = p2*(sqrt(d1*d1-r*r)/d1)+p;
	return make_pair(p1,p2);
}

//intersecao entre reta e circunferencia
bool intersect_line_circun(pt center, lf r, pt a, pt b, pt& r1, pt& r2){
  pt close = closest_point(a, b, center);
  lf x = dist(center, close);
  if( cmp(x, r) > 0 ) return false;
  lf d = sqrt(r*r - x*x);
  pt v = (b - a);
  r1 = close - (v*d/norma(v));
  r2 = close + (v*d/norma(v));
  return true;
}

//intersecao de ciucunferencias
bool intersect(pt c1, lf r1, pt c2, lf r2, pt& p1, pt& p2){
  lf d = dist(c1, c2);
  if(r1 < r2) { swap(c1, c2); swap(r1, r2); }
  if( cmp(d, r1+r2) > 0 || cmp(d, r1-r2) < 0) return false; //nao tem intersecao
  if( !cmp(d) && !cmp(r1, r2) ) return true; //sao iguais

  pt v = c2 - c1;
  p1 = c1 + v*r1/norma(v);
  if( !cmp(d-r1-r2) || !cmp(d+r2-r1) ){ p2 = p1; return true; } //tengencia interna/externa

  lf theta = angle(r2, d, r1);
  p2 = rotate(c1, p1, theta);
  p1 = rotate(c1, p1, -theta);
  return true;
}

// dado 2 pts do circulo e seu raio,achamos seu centro
bool cicle2PtsRad(pt p1,pt p2,lf r, pt &c){
  lf d2 = (p1.x - p2.x)*(p1.x-p2.x) + (p1.y - p2.y)*(p1.y-p2.y);
  lf det = r*r / d2 - 0.25;
  if(det < 0.0) return false;
  lf h = sqrt(det);
  c.x = (p1.x+p2.x)*0.5 + (p1.y - p2.y)*h;
  c.y = (p1.y+p2.y)*0.5 + (p1.x - p2.x)*h;
  return true;
}

// dado 3 pts(A,B,C) da circunferencia e facil achar o centro
// reta ortogonal a reta AB que passa pelo pt medio entre A e B
// itercecção com
// reta ortogonal a reta BC que passa pelo pt medio entre B e C
void AchaCentroCircunferencia3pts(pt a, pt b, pt c, pt &CENTRO){
  line l1,l2,l3,l4;
  Toline(a,b,l1);
  Toline(c,a,l2);
  lineperpendicular(l1,ptmedio(a,b),l3);
  lineperpendicular(l2,ptmedio(c,a),l4);
  Intersecao(l3,l4,CENTRO);
}


// retorna 0 para dentro do circulo, 1 para borda, 2 para fora do circulo
int dentroCirculo(pt p, pt c, lf R){
  lf dx = p.x - c.x , dy = p.y - c.y;
  lf Euc = dx*dx + dy*dy, rSq = R*R;
  return (cmp(Euc,rSq) < 0 ? 0 : fabs(Euc-rSq) < EPS ? 1 : 2);
}

// ************ operacoes com retangulos/box *********

struct box{
  pt lowerLeft,upperRight;
  box(pt a, pt b){
    lowerLeft.x = min(a.x,b.x);
    lowerLeft.y = min(a.y,b.y);
    upperRight.x = max(a.x,b.x);
    upperRight.y = max(a.y,b.y);
  }
  box(){}
};

// interseccao entre dois boxs
bool SobrePosicao(box a, box b, box &ans){
  lf maxX = max(a.lowerLeft.x, b.lowerLeft.x);
  lf minX = min(a.upperRight.x, b.upperRight.x);
  lf maxY = max(a.lowerLeft.y, b.lowerLeft.y);
  lf minY = min(a.upperRight.y, b.upperRight.y);
  if (maxX >= minX || minY <= maxY)
      return false;
  ans = box{ pt(maxX, maxY) , pt(minX, minY) };
  return true;
}

//testa se c esta na caixa limitada por a e b
bool in_box(pt a, pt b, pt c){
    return ( cmp(c.x, min(a.x, b.x)) >= 0 && cmp(c.x, max(a.x, b.x)) <= 0
        &&   cmp(c.y, min(a.y, b.y)) >= 0 && cmp(c.y, max(a.y, b.y)) <= 0 );
}

/// ****************** OPERACOES COM POLIGONOS *******************

int side_sign(pt a, pt b, pt c){ return cmp(signed_area(a, b, c)); }

//Determina se o poligono simples eh convexo
// HORARIO OU ANTIHORARIO
bool is_convex(vector<pt>& p){ // P[n] == P[0]
  int left = 0, right = 0, side;
  for(int i = 0; i < p.size(); i++){
    side = side_sign(p[i], p[(i+1)%p.size()], p[(i+2)%p.size()]);
    if(side < 0) right++;
    if(side > 0) left++;
  }
  return !(left && right);
}

// POLIGONO CONVEXO OU CONCAVO, horario ou antihorario
lf Area(const vector<pt> &P){ // P[n] == P[0]
  lf A = 0.0,x1,y1,x2,y2;
  for(int i = 0 ; i < (int) P.size()-1 ; ++i){
    x1 = P[i].x; x2 = P[i+1].x;
    y1 = P[i].y; y2 = P[i+1].y;
    A += (x1*y2 - x2*y1);
  }
  return fabs(A)/2.0;
}


// SENTIDO HORARIO!!!!!!!!
bool is_convex2(vector<pt>& P){
  if(P.size() <= 3) return false;
  bool dir = (cross(P[0],P[1],P[2]) > 0);
  for(int i = 1 ; i < P.size()-1 ; ++i){
    if((cross(P[i],P[i+1],P[(i+2)==P.size()?1:i+2]) > 0) != dir) return false;
  }
  return true;
}

// VERIFICA SE O pt ESTA NO POLIGONO CONVEXO (triangulo e o caralho a4 que seja convexo)
// SENTIDO HORARIO!!!!!!!!
bool InConvexPolygon(pt P, const vector<pt> &poly){
  for(int i=0;i<(int)poly.size()-1;i++){
    if(cross(P,poly[i+1],poly[i]) >=0 ) return false;
    // > 0 , nao aceita borda
    // >= 0, aceita a borda
  }
  return true;
  // sentido antihorario da um reverse no poligono...
}

// centro de massa de um conjunto de pts - poligono convexo
// TANTO FAZ O SENTIDO
pt CentroDeMassa(vector<pt> P){  // CENTROIDE
  P = CH(P);
  lf cx = 0.0,cy = 0.0;
  for(int i = 0 ; i < (int)P.size()-1 ; ++i){
    cx += (P[i].x+P[i+1].x)*(P[i].x*P[i+1].y - P[i+1].x*P[i].y);
    cy += (P[i].y+P[i+1].y)*(P[i].x*P[i+1].y - P[i+1].x*P[i].y);
  }
  lf Ar = area(P);
  return pt(cx/(6.0*Ar),cy/(6.0*Ar));
}

// TANTO FAZ O SENTIDO
inline lf Petimeter(vector<pt> & P){
  lf p = 0;
  for(int i = 1 ; i < sz(P) ; ++i)
    p += hypot(P[i].x-P[i-1].x,P[i].y-P[i-1].y);
  return p;
}

// borda e considerado dentro
// poligono pode ser concavo ou convexo
// SENTIDO HORARIO!!!!!!!!!!!
bool inside_poly1(pt pt, const vector<pt> &P){
  if((int)P.size() == 0) return false;
  lf sum = 0;
  for(int i = 0 ; i < (int) P.size() - 1 ; ++i){
    if(ccw(pt,P[i],P[i+1]))  sum += angle(P[i],pt,P[i+1]);
    else                     sum -= angle(P[i],pt,P[i+1]);
  }
  return fabs(fabs(sum) - 2.*PI) < EPS;
  return fabs(fabs(sum) - 2.*PI) < EPS;
}

//testa se o ponto esta dentro de um poligono
// (nao necessariamente convexo)
// TANTO FAZ O SENTIDO
bool inside_poly2(pt p, polygon poly){
  poly.push_back(poly[0]);

  for(int i = 0; i < poly.size()-1; i++)
      if(point_and_seg(poly[i], poly[i+1], p)) return true; //na borda

  for(int i = 0; i < poly.size()-1; i++) poly[i] = poly[i] - p;
  p = pt(0, 0);

  lf theta, y;

  while(true){
		theta = (lf)rand()/10000.0;

		bool inter = false;
		//evita que um ponto fique no eixo x
		for(int i = 0; i < poly.size()-1; i++){
				poly[i] = rotate(poly[i], theta);
				if( !cmp(poly[i].x) ) inter = true;
		}

		if( !inter ){
			poly[poly.size()-1] = poly[0];
			//testa as possiveis intersecoes
			for(int i = 0; i < poly.size()-1; i++){
				if( cmp( poly[i].x * poly[i+1].x ) < 0 ){
					y = poly[i+1].y - poly[i+1].x * (poly[i].y - poly[i+1].y) / (poly[i].x - poly[i+1].x);
					if( cmp(y) > 0 ) inter = !inter; //se interecao valida
				}
			}
			return inter; //testa a paridade da semi-reta vertical partindo de p
		}
	}
  return true;
}

// =================== CONVEX HULL Graham's Scan algorithm  ==================

pt pivo(0,0);
bool angleCmp(pt a, pt b){    // funcao para ordernar os pts
  if(cross(pivo,a,b) == 0)           // caso especial
    return dist(pivo,a) < dist(pivo,b);     // qual esta mais perto..
  lf d1x = a.x - pivo.x,d1y = a.y - pivo.y; // coordenadas do 'vetor'(a,pivo) com orgiem em (0,0)
  lf d2x = b.x - pivo.x,d2y = b.y - pivo.y; // coordenas do 'vetor' (b,pivo) com origem em (0,0)
  /* ANGULO DE A MENOR QUE B .: A < B !!!! */
  return (atan2(d1y,d1x) - atan2(d2y,d2x) ) < 0; // compara os 2 angulos em relacao ao pivo...
}
/// gera a envoltoria convexa no sentido ANTI-HORARIO
/// 1) seleciona pivo (menor y mais a esquerda)
/// 2) ordena de acordo com o pivo
/// 3) faz casca
vector<pt> GrahamScan(vector<pt> P){
  int i,j,n = P.size();
  if(n < 3){   // corne case
      if(!(P[0] == P[n-1])) P.push_back(P[0]);
      return P;
  }
  // selecionar o pivo!
  // pivo é o pt com menor 'y'
  int PO = 0;
  for(i = 1 ; i < n ; ++i){
      // menor valor 'y'    ou       mesmo 'y' e esta mais a esquerda
    if( ( P[i].y < P[PO].y )|| (P[i].y == P[PO].y && P[i].x > P[PO].x)){
      PO = i;
    }
  }
  swap(P[0],P[PO]);
  // ******** ordenar de acordo com o pivo
  pivo = P[0];
  sort(++P.begin(),P.end(),angleCmp);
  // construir a casca convexa apartir dos testes ccw
  vector<pt> S;
  S.pb(P[n-1]),S.pb(P[0]),S.pb(P[1]);
  i = 2;
  while(i < n){
      j = (int) S.size()-1;
      if(ccw(S[j-1],S[j],P[i])) S.pb(P[i++]);
      else S.pop_back();
  }
  return S;
}

// =========================== CONVEX HULL Monotone Chain =======================
// convex hull que pega pontos colineares de acordo com a o produto vetorial
vector<pt> MonotoneChain(vector<pt> P){
  // corne case : 1 || 2 pts
  sort(P.begin(),P.end());
  // para pontos repetidos
  // P.resize( unique( P.begin(), P.end() ) - P.begin() ) ;
  if(P.size() == 3){
    P.pb(P[0]);   return P;
  }
  vector<pt> ch;
  int n = sz(P);
  for(int i = 0 ; i < n ; ++i){
    while(sz(ch) >= 2 && cross(P[i],ch[sz(ch)-1],ch[sz(ch)-2]) <= 0) ch.pop_back();
    ch.pb(P[i]);
  }
  int casco = ch.size()+1;
  for(int i = n-1; i >= 0 ; --i){
    while(sz(ch) >= casco && cross(P[i],ch[sz(ch)-1],ch[sz(ch)-2]) <= 0) ch.pop_back();
    ch.pb(P[i]);
  }
  return ch;
}

// INTERSEÇÂO DE 2 POLIGONOS
//intersecao de dois poligonos convexos
bool intersect(vector<pt> a, vector<pt> b, vector<pt>& inter){ // testada
    vector<pt> pts; pt p;

    //pontos dentro da regiao
  for(int i = 0; i < a.size(); i++)
    if(inside_poly1(a[i], b))pts.push_back(a[i]);
    
  for(int i = 0; i < b.size(); i++)
    if(inside_poly1(b[i], a)) pts.push_back(b[i]);

  //pontos gerados pela intersecao de segmentos
  for(int i = 0; i < a.size(); i++)
    for(int j = 0; j < b.size(); j++){
      // intersecao de segmentos
      if(intersect_seg(a[i], a[(i+1)%a.size()], b[j], b[(j+1)%b.size()], p) && !(p == pt(INF, INF)) ){
        pts.push_back(p);
      }
    }

  //sem poligono de intersecao
  if(pts.size() <= 1) return false;
  //faz o fecho convexo da solucao
  convex_hull(pts, inter); return true;
}


/// ESSA FUNCAO AQUI, PEGA SOMENTE O POLIGONO CORTADO QUE ESTA A ESQUERDA...
/// SE EU QUISER O OUTRO LADO QUE NAO E O ESQUERDO, E SO INVERTER OS ptS 'A' E 'B'
vector<pt> cut_polygon1(pt a, pt b, const vector<pt> &Q) {
  
  vector<pt> P;
  
  for (int i = 0; i < (int)Q.size(); i++) {
    lf left1 = cross(b-a,Q[i]-a), left2 = 0;

    if (i != (int)Q.size()-1) left2 = cross(b-a,Q[i+1]-a);

    if (left1 > -EPS) P.push_back(Q[i]); // Q[i] is on the left of ab

    if (left1 * left2 < -EPS) // edge (Q[i], Q[i+1]) crosses line ab
      P.push_back(lineIntersectSeg(Q[i], Q[i+1], a, b));
  }
  
  if (!P.empty() && !(P.back() == P.front()))
    P.push_back(P.front()); // make P’s first pt = P’s last pt
    
  return P;
}

//Corta o poligono pela reta ab
//pol1 - poligono do lado esquerdo
//pol2 - poligono do lado direito
void cut_polygon2(polygon pol, pt a, pt b, polygon& pol1, polygon& pol2){
  polygon pp, pn;
  pt p1, p2, r;
  for(int i = 0; i < pol.size(); i++){
    p1 = pol[i]; p2 = pol[(i+1)%pol.size()];
    int side = side_sign(a, b, p1);
    if(side >= 0) pp.push_back(p1);
    if(side <= 0) pn.push_back(p1);

    if(intersect(a, b, p1, p2, r) && (r == pt(INF, INF))){
        if(point_and_seg(p1, p2, r)){
            pp.push_back(r); pn.push_back(r);
        }
    }
    if(pp.size() > 2) convex_hull(pp, pol1);
    if(pn.size() > 2) convex_hull(pn, pol2);
  }
}

inline bool read(pt &p){ if(cin>>p.x>>p.y) return true; return false;}
inline void print(pt p){ cout << p.x<<" " << p.y; }

/// EXTRA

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
