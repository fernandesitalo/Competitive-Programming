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

