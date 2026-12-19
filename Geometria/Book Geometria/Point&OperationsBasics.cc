#include <bits/stdc++.h>
using namespace std;

typedef long double lf;

const double pi = acos(-1.0);
const double inf = 1e50;

#define eps 1e-9
#define DEG_to_RAD(theta_) (pi*theta_/180.0)
#define RAD_to_DEG(rad_) (rad_*180.0/pi)

/// SOBRECARGA  SET COM MELHOR PRECISAO...
set<lf,bool(*)(const lf&,const lf&)> temp([&](const lf & a,const lf & b){
		return (b > a+eps);}); 
		
/// SOBRECARGA MAP COM MELHOR PRECISAO...	
map<lf,int,bool(*)(const lf &,const lf &) > mp([&](const lf &a, const lf &b){
	return b > a+eps;});


/*
Comparacao com doubles:

x == y	--> fabs(x-y) < eps
x <  y 	--> x <= y - eps
x >  y 	--> x >= y + eps
	
 1   ->  x > y
 0   ->  x = y
 -1  ->  x < y
*/
inline int cmp(lf x,lf y = 0){
  return (x <= y + eps) ? (x+eps < y) ? -1 : 0 : 1;
}

struct pt{
  lf x,y;
  pt(): x(0),y(0){}
  pt(lf x, lf y):x(x),y(y){}
  
  bool operator < (const pt other) const {
    if(fabs( x- other.x ) > eps) return x < other.x; // x != x.other
    return y < other.y;     // x == x.other
  }
  bool operator == (const pt other) const {
    return (fabs(x-other.x) < eps && (fabs(y-other.y)) < eps);
  }
  bool operator != (const pt other) const {
    return (fabs(x-other.x) > eps || (fabs(y-other.y)) > eps);
  }
  pt operator - (const pt other) const{ 
		return pt(x-other.x,y-other.y); 
	}
  pt operator + (const pt other) const{	
		return pt(x+other.x,y+other.y); 
	}
  pt operator * (lf k){ 
			return pt(x * k, y * k);
	}
	pt operator / (lf k){
		return pt(x / k, y / k); 
	}
};

// distancia euclidiana
lf dist(pt p1,pt p2){  return hypot(p1.x - p2.x,p1.y-p2.y); }

// distancia euclidiana^2
lf dist2(pt p1,pt p2){
	return (p1.x-p2.x)*(p1.x-p2.x)+ (p1.y-p2.y)*(p1.y-p2.y);
}

/*
rotacionar o pt (p) theta graus 
no sentido ANTIHORARIO em relacao a origem(0,0)
theta em radianos		!! */
pt rotate(pt p, lf theta){
  return pt(p.x*cos(theta) - p.y*sin(theta),p.x*sin(theta) + p.y*cos(theta));
}

//gira (ponto) em torno de (origem) por theta radianos
pt rotate(pt origem, pt ponto, lf theta){
  return origem + rotate(ponto-origem, theta);
}

//reflete (c) em torno de (a)----(b)
pt reflect(pt a, pt b, pt c){
	lf theta = angle(a, b, c);
	return rotate(c-a, -2.0*theta) + a;
}

// fazer um vetor : (final) - (inicio)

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

// produto vetorial || determinante
lf cross(pt a, pt b, pt p){ 
	return (a.y*p.x)+(a.x*b.y)+(b.x*p.y)-(a.x*p.y)-(b.y*p.x)-(a.y*b.x); 
}
lf cross(pt a,pt b){ 
	return a.x*b.y - a.y*b.x;
}


/*
 ponto (p) , linha (a)-----(b) 		(a-> inicio, b-> final)
 cross(p,a,b) == cross(a-p,b-p) 
 cross(a,b,p) == cross(a-p,b-p) == cross(p-a,p-b)

 0  -> os pts sao colineares
 1  -> o pt p esta a direita da reta ab
-1 -> o pt p esta a esquerda da reta ab
 importante!!! pt (p) primeiro, depois a line (inicio)-----(fim)
*/

inline int orientacao(pt p, pt a, pt b){
  lf det = cross(a-p,b-p); 
  return fabs(det) < eps ? 0 : det > 0 ? 1 : -1 ;
}

inline int orientacao(pt a, pt b){
  lf c = cross(a,b);
  if(c == 0) return 0;
  return c > 0 ? 1 : -1;
}


// area TRIANGULO com sinal
lf signed_area(pt a, pt b, pt c){ return cross(a-c,b-c)/2.0; }
