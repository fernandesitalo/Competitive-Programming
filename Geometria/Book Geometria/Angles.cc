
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
