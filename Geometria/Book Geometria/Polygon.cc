#define pb push_back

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
