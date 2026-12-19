
// constructor of line 		***CP3***
struct line{
  lf a,b,c;
  line(pt p1, pt p2){
    if(fabs(p1.x-p2.x) < eps){
      a = 1.0 , b = 0.0 ,c = -p1.x;
    }else{
      a = -(lf)(p1.y-p2.y)/(p1.x-p2.x);
      b = 1.0;
      c = -(lf)(a*p1.x) - p1.y;
    }
  }
  line(){}
};

// convert point and gradient/slope to line 	***CP3***
void pointSlopeToLine(pt p, lf m, line &l) { 
	l.a = -m; // always -m
	l.b = 1; // always 1
	l.c = -((l.a * p.x) + (l.b * p.y)); 
}

//  linhas paralelas	***CP3***
bool Parallel(line l1,line l2){
	return (fabs(l1.a-l2.a) < eps) && fabs(l1.b-l2.b) < eps; 
}

// linhas iguais		***CP3***
bool Same(line l1, line l2){ 					
	return Parallel(l1,l2) && (fabs(l1.c-l2.c) < eps); 
}

//interseccao entre as retas l1 e l2 , guarda em inter 	***CP3***
bool Intersect(line l1,line l2,pt &inter){
  if(Parallel(l1,l2)) return false;
  inter.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);
  if(fabs(l1.b) > eps) inter.y = -(l1.a * inter.x + l1.c);
  else                 inter.y = -(l2.a * inter.x + l2.c);
  return true;
}

// line perpendicular a l, que passa pelo pt p		***CP3***
void lineperpendicular(line l, pt p, line &l1){ 
  // l => ax+by+c = 0
  if(fabs(l.a) < eps){ // l é horizontal
    l1.a = 1.0;
    l1.b = 0.0;
    l1.c = -p.x;
    return;
  }
  l1.a = -l.b/l.a;
  l1.b = 1.0;
  l1.c = (lf) - p.y + (l.b*p.x)/l.a;
}


//interseccao entre as retas a-b e c-d , guarda em inter
bool intersect(pt a, pt b, pt c, pt d, pt& inter){
  lf det = cross(b-a, d-c);
  if(fabs(det) < eps){
      if( fabs( cross((a-c),(b-c))/2.0 ) < eps){
          inter = pt(inf, inf);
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
bool intersect(line l1,line l2, pt & inter){
  if(Parallel(l1,l2)) return false;
  inter.x = cross(pt(-l1.c,l1.b),pt(-l2.c,l2.b))/cross(pt(l1.a,l1.b),pt(l2.a,l2.b));
  inter.y = cross(pt(l1.a,-l1.c),pt(l2.a,-l2.c))/cross(pt(l1.a,l1.b),pt(l2.a,l2.b));
  return true;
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
