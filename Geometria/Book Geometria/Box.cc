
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
