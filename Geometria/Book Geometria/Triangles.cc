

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
