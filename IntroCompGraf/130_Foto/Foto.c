#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct obj{
 int v,f,a;//número de vértices, faces e arestas do objeto
 double	(*g)[3],(*t)[3];//vértices (geometria) e transformada
 unsigned short int *T,**F;//topologia
 float *c,*d;//cos, deep
}Obj;


double vec_dot(double *a, double *b);
void vec_sub (double *a, double *b, double *c); 
void vec_pro(double *a, double *b, double *c);
float cor(double *a, double *b, double *c, double *L);
void merge(unsigned int *x, unsigned int *n, float *w, unsigned int I, unsigned int F);
void order(unsigned int *x, unsigned int *n, float *w, unsigned int I, unsigned int F);
void vec_mul(double *a, double b[][4], double *c);
void matrix_mul(double a[][3], double b[][4], double c[][3], int n);
void build_cam(double C[][4], double *L);

void main(int argc, char **argv){
 if (argc != 3) exit(0);
 
 int indiceI;
 int indiceJ;
 int indiceK;
 int largura  = 800;
 int altura   = 600;
 unsigned char cmax = 255;
 FILE *arquivo;

 int i,j,K,*f,*g;
 unsigned short int *k;
 float *d;
 double C[4][4],L[3];//câmera,lente
 Obj M;//objeto

 build_cam(C,L);

 FILE *f1 = fopen(argv[1],"r");
 fscanf(f1,"OFF\n");
 fscanf(f1,"%u %u %u\n",&M.v,&M.f,&M.a);
 
 M.g = malloc(3*M.v*sizeof(double));
 for(i=0;i<M.v;i++) fscanf(f1,"%lf %lf %lf\n",&M.g[i][0],&M.g[i][1],&M.g[i][2]);
 
 M.T = malloc(((M.a<<1)+M.f)*sizeof(short int));
 for(k=M.T,i=0;i<M.f;i++){
  fscanf(f1,"%hu",k);
  K=*k++;
  for(j=0;j<K;j++,k++){
   fscanf(f1,"%hu",k);}}
 fclose(f1);

 M.t = malloc(3*M.v*sizeof(double));
 matrix_mul(M.g,C,M.t,M.v);

 M.F = malloc(M.f*sizeof(short int*));
 M.d = malloc(M.f*sizeof(float));
 f = malloc(M.f*sizeof(int));
 g = malloc(M.f*sizeof(int));
 for(k=M.T,d=M.d,i=0;i<M.f;i++,d++){
  f[i]=g[i]=i; 
  M.F[i]=k; 
  K=*k++;
  *d=0;
  for(j=0;j<K;j++,k++) *d+=M.t[*k][2];
  *d/=K;}

 order(f,g,M.d,0,M.f-1); //armazena em g os índices da ordem dos termos da lista de faces pela distância
 free(f);

 M.c = malloc(M.f*sizeof(float));
 for(d=M.c,i=0;i<M.f;i++){
   k=M.F[i];
   d[i]=cor(M.g[k[1]],M.g[k[2]],M.g[k[3]],L);}

  // ====================
  // Bloco que imprime o resultado
  
  unsigned char img[altura][largura][3];
  double centrox, centroy;  
  for (indiceI = 0; indiceI < altura; indiceI++)
      for (indiceJ = 0; indiceJ < largura; indiceJ++){
        img[indiceI][indiceJ][0] = 255;
        img[indiceI][indiceJ][1] = 255;
        img[indiceI][indiceJ][2] = 255;}
  
  // A imagem projetada devolve em um quadrado com as coordenadas: X=[-4, 4] e Y=[-3, 3]
  // e a foto tem 800x600, queremos que X=[0, 800] e Y=[0, 600]
  // X = (X + 4) * 100
  // Y = (3 - Y) * 100
  
  // M.F é o vetor ponteiro das faces
  // M.f é a quantidade de faces dos triângulos, por isso a comparação sendo com ela
  // a variável tom será usada para cada face dos triângulos
  int fE = 100;
  for (int face = 0; face < M.f; face++) {
    k = M.F[g[face]];
    unsigned char tom = 127 + abs(128 * M.c[g[face]]);
    // x1 = M.t[k[1]][0], y1 = M.t[k[1]][1]
    // x2 = M.t[k[2]][0], y2 = M.t[k[2]][1]
    // x3 = M.t[k[3]][0], y3 = M.t[k[3]][1]
    double x0 = (M.t[k[1]][0] + 4) * fE,  y0 = (3 - M.t[k[1]][1]) * fE;
    double x1 = (M.t[k[2]][0] + 4) * fE,  y1 = (3 - M.t[k[2]][1]) * fE;
    double x2 = (M.t[k[3]][0] + 4) * fE,  y2 = (3 - M.t[k[3]][1]) * fE;

    double AB[2] = {y0 - y1, x1 - x0};
    double BC[2] = {y1 - y2, x2 - x1};
    double CA[2] = {y2 - y0, x0 - x2};
    
    for (indiceI = 0; indiceI < altura; indiceI++)
          for (indiceJ = 0; indiceJ < largura; indiceJ++){
            double rAB = (AB[0]*(indiceJ - x0) + AB[1]*(indiceI - y0));
            double rBC = (BC[0]*(indiceJ - x1) + BC[1]*(indiceI - y1));
            double rCA = (CA[0]*(indiceJ - x2) + CA[1]*(indiceI - y2));

            if (rAB > 0 && rBC > 0 && rCA > 0 || rAB < 0 && rBC < 0 && rCA < 0)
              for (int indiceK = 0; indiceK < 3; indiceK++)
                img[indiceI][indiceJ][indiceK] = tom;
          }
    }
  arquivo = fopen(argv[2], "w");
  
  fprintf(arquivo, "P3\n");
  fprintf(arquivo, "%u %u\n%u\n", largura, altura, cmax);

  for (indiceI = 0; indiceI < altura; indiceI++){
        for (indiceJ = 0; indiceJ < largura; indiceJ++)
          for (indiceK = 0; indiceK < 3; indiceK++)
            fprintf(arquivo, "%hhu ", img[indiceI][indiceJ][indiceK]);
        fprintf(arquivo, "\n");}
  
  fclose(arquivo);
  }

  // ====================

double vec_dot(double *a, double *b){//a.b
 return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];} 

void vec_sub (double *a, double *b, double *c){//c=a-b
 c[0]=a[0]-b[0];
 c[1]=a[1]-b[1];
 c[2]=a[2]-b[2];}
 
void vec_pro(double *a, double *b, double *c){//c=axb
 c[0]=a[1]*b[2]-a[2]*b[1];
 c[1]=a[2]*b[0]-a[0]*b[2];
 c[2]=a[0]*b[1]-a[1]*b[0];}

float cor(double *a, double *b, double *c, double *L){
 double s[3],t[3],u[3];
 vec_sub(c,b,s);
 vec_sub(a,b,t);
 vec_pro(s,t,u);
 vec_sub(L,b,t);
 s[0]=vec_dot(u,t);
 s[1]=vec_dot(u,u);
 s[2]=vec_dot(t,t);
 return s[0]/sqrt(s[1]*s[2]);}

void vec_mul(double *a, double b[][4], double *c){//nx3 . 4x4
 int i,j;
 float t;
 for(j=0;j<3;j++){c[j]=a[0]*b[0][j]; for(i=1;i<3;i++) c[j]+=a[i]*b[i][j]; c[j]+=b[3][j];}
                     t=a[0]*b[0][3]; for(i=1;i<3;i++)    t+=a[i]*b[i][3];    t+=b[3][3];
 c[0]/=t; c[1]/=t; c[2]/=t;}

void matrix_mul(double a[][3], double b[][4], double c[][3], int n){//c=ab
 int i;
 for(i=0;i<n;i++) vec_mul(a[i],b,c[i]);}

void build_cam(double C[][4], double *L){
 int i,j;
 FILE *f = fopen("cam.txt","r");
 fscanf(f,"%lf %lf %lf\n",&C[0][3],&C[1][3],&C[2][3]);//Lente
 fscanf(f,"%lf %lf %lf\n",&C[0][2],&C[1][2],&C[2][2]);//Foco
 fscanf(f,"%lf\n",&C[3][3]);
 fclose(f);
 for(i=0;i<3;i++) L[i]=C[i][3];//Carrega L para o main
 //Carregando triedro
 for(i=0;i<3;i++) C[i][2]-=C[i][3];//(a,b,c)
 C[0][0]=C[1][2];
 C[1][0]=-C[0][2];
 C[2][0]=0;//(b,-a,0) para a direita
 C[0][1]=-C[0][2]*C[2][2];
 C[1][1]=-C[1][2]*C[2][2];
 C[2][1]=C[0][0]*C[0][0]+C[1][0]*C[1][0];//(-ac,-ab,a^2+b^2) para cima
 //Normas dos vetores
 C[3][0]=sqrt(C[2][1]);//|(a,b,0)|
 C[3][2]=sqrt(C[2][1]+C[2][2]*C[2][2]);//|(a,b,c)|
 C[3][1]=C[3][0]*C[3][2];//|(a,b,0)|*|(a,b,c)|
 //Normalizando triedro da rotação
 for(j=0;j<3;j++) for(i=0;i<3;i++) C[i][j]/=C[3][j];
 //Translação
 for(j=0;j<3;j++) for(C[3][j]=0,i=0;i<3;i++) C[3][j]-=(C[i][j]*C[i][3]);
 //Zoom e perspectiva
 for(i=0;i<4;i++) C[i][3]=C[i][2]/C[3][3];
 C[3][2]-=1;
 
//Apagar
 for(i=0;i<4;i++){for(j=0;j<4;j++) printf("%.3g ",C[i][j]);printf("\n");}
}

 void merge(unsigned int *x, unsigned int *n, float *w, unsigned int I, unsigned int F){
  unsigned int i, j, k, l, e, f, g, a, b, c;
  e=(F-I)/2+1; f=F-I+1-e; //e, f: tamanhos dos arrays 1 e 2
  i=a=I; b=(I+F)/2+1;
  j=k=0;
  while(j<e){
    if(w[x[a]]<w[x[b]]){
      c=a; a=b; b=c; //swap
      g=e; e=f; f=g;
      l=j; j=k; k=l;}
    n[i]=x[a];
    a++; i++; j++;}
  c=a; a=b; b=c; //swap
  g=e; e=f; f=g;
  l=j; j=k; k=l;  
  while(j<e){n[i]=x[a]; a++; i++; j++;}
}

void order(unsigned int *x, unsigned int *n, float *w, unsigned int I, unsigned int F){
  if (I==F);
  else if ((I+1)==F){
    if(w[x[I]]<w[x[F]]){n[I]=x[F]; n[F]=x[I];}}
  else{
    order (n,x,w,I,(I+F)/2);
    order (n,x,w,(I+F)/2+1,F);
    merge (x,n,w,I,F);} //flip x e n
}
