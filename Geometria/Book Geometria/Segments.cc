

// checa se o ponto (p) esta entre (a) e (b)
bool onSegment(pt a, pt p, pt b) { 
	if(cross(a-p,b-p)) return false;	// checar se sao colineares!
  return (p.x <= max(a.x, b.x) && p.x >= min(a.x, b.x) && 
							p.y <= max(a.y, b.y) && p.y >= min(a.y, b.y));
}

bool in_box(pt a, pt b, pt c){
    return ( cmp(c.x, min(a.x, b.x)) >= 0 && cmp(c.x, max(a.x, b.x)) <= 0
        &&   cmp(c.y, min(a.y, b.y)) >= 0 && cmp(c.y, max(a.y, b.y)) <= 0 );
}

//verifica se o ponto c se encontra no segmento ab
bool pt_and_seg(pt a,pt b, pt c){ // o ponto p esta no segmento ab ?
  if( cross(a, b, c) != 0 ) return false;
  return in_box(a, b, c);
}

// 0 --> The points are colinear 
// 1 --> Clockwise 
//-1 --> Counterclockwise 
int orientation(pt p, pt q, pt r) {  // segmento (p----q)   ponto r
    int val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y); 
    if (val == 0) return 0;  // colinear 
    return (val > 0)? 1: 2; // clock or counterclock wise 
} 
  
// The main function that returns true if line segment 'p1q1' 
// and 'p2q2' intersect. 
bool intersectSegmentos(pt p1, pt q1, pt p2, pt q2) { 	// funcao 1
		// orientacao das extremidades de um segmento em relacao ao outro
    int o1 = orientation(p1, q1, p2); 
    int o2 = orientation(p1, q1, q2); 
    int o3 = orientation(p2, q2, p1); 
    int o4 = orientation(p2, q2, q1); 
  
    // General case 
    if (o1 != o2 && o3 != o4) 
        return true; 
  
 // tomar cuidado com estes casos !! - a questão realmente quer isso?!
    // p1, q1 and p2 are colinear and p2 lies on segment p1q1 
    if (o1 == 0 && onSegment(p1, p2, q1)) return true; 
  
    // p1, q1 and q2 are colinear and q2 lies on segment p1q1 
    if (o2 == 0 && onSegment(p1, q2, q1)) return true; 
  
    // p2, q2 and p1 are colinear and p1 lies on segment p2q2 
    if (o3 == 0 && onSegment(p2, p1, q2)) return true; 
  
     // p2, q2 and q1 are colinear and q1 lies on segment p2q2 
    if (o4 == 0 && onSegment(p2, q1, q2)) return true; 
  
    return false; 
} 

bool IntersecaoDeSegmentos(pt p1, pt p2, pt p3, pt p4) { // funcao 2
  // Store the values for fast access and easy
  // equations-to-code conversion
  long long x1 = p1.x, x2 = p2.x, x3 = p3.x, x4 = p4.x;
  long long y1 = p1.y, y2 = p2.y, y3 = p3.y, y4 = p4.y;
  if (p1 == p3 || p1 == p4 || p2 == p3 || p2 == p4) return 1;
  
  //printf("(%d, %d) to (%d, %d) with (%d, %d) to (%d, %d)\n", x1, y1, x2, y2, x3, y3, x4, y4);
  
  long long d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
  // If d is zero, there is no intersection
  //cout << d << endl;
  if (d == 0) return 0;
   
  // Get the x and y
  long long pre = (x1*y2 - y1*x2), post = (x3*y4 - y3*x4);
  double x = double( pre * (x3 - x4) - (x1 - x2) * post ) / d;
  double y = double( pre * (y3 - y4) - (y1 - y2) * post ) / d;
   
  // Check if the x and y coordinates are within both lines
  if ( x < min(x1, x2) - EPS || x > max(x1, x2) + EPS || x < min(x3, x4) - EPS || x > max(x3, x4) + EPS ) return 0;
  if ( y < min(y1, y2) - EPS || y > max(y1, y2) + EPS || y < min(y3, y4) - EPS || y > max(y3, y4) + EPS ) return 0;
   
  // Return the point of intersection
  return 1;
}


//testa se exsite interseccao entre os dois segmentos
bool intersect_seg(pt a, pt b, pt c, pt d, pt& inter){
    if( !intersect(a, b, c, d, inter) ) return false; //segmentos paralelos
    if( inter == pt(inf, inf) )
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
lf distToline(pt p, pt a, pt b,pt &c){              // mesma da closest_pt
  pt ap = p-a;
  pt ab = b-a;
  lf u = dot(ap,ab) / norma2(ab);
  c = translate(a,scale(ab,u));
  return dist(p,c);
}

//determina o ponto mais proximo de c na reta ab
pt closest_pt(pt a, pt b,pt c){//_ ufg              // mesma que a distToline
  //se colinares
  if( fabs( signed_area(a, b, c) ) < eps) return c;
  pt dir = b-a;
  return a + ( dir*dot(dir, c-a)/norma2(dir) );
}


// ponto:	(r)  		segmento:	(p)---(q)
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

  return fabs(cross(A,B))/sqrt(c); // altura do triangulo formado....
  // relacoes no triangulo retangulo
}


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

//determina o ponto mais proximo de p no segmento ab
pt closest_pt_seg(pt a, pt b, pt c){ 			// mesma que distPtSeg
    if( fabs( cross((a-c),(b-c))/2.0 ) < eps) return c;
    pt close = closest_pt(a, b, c);
    if( in_box(a, b, close) ) return close;
    return dist(a, c) < dist(b, c) ? a : b;
}


