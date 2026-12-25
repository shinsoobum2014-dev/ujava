#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {int str; double num; char text[2048];} Value;
typedef struct {char name[128];Value v;} Var;
static Value stack[4096];static int sp;static Var vars[1024];static int nv;
static void die(const char*m){fprintf(stderr,"UJVM: %s\n",m);exit(1);}
static void push(Value v){if(sp>=4096)die("stack overflow");stack[sp++]=v;}
static Value pop(void){if(!sp)die("stack underflow");return stack[--sp];}
static int find(const char*n){for(int i=0;i<nv;i++)if(!strcmp(vars[i].name,n))return i;return -1;}
static void store(const char*n,Value v){int i=find(n);if(i<0){if(nv>=1024)die("too many variables");i=nv++;snprintf(vars[i].name,sizeof vars[i].name,"%s",n);}vars[i].v=v;}
static Value load(const char*n){int i=find(n);if(i<0){fprintf(stderr,"UJVM: undefined variable '%s'\n",n);exit(1);}return vars[i].v;}
static void numeric(Value v){if(v.str)die("arithmetic requires numbers");}
int main(int argc,char**argv){
 if(argc!=2){fprintf(stderr,"Usage: ujvm program.ujc\n");return 2;}
 FILE*f=fopen(argv[1],"r");if(!f){perror(argv[1]);return 1;}char line[8192],op[64],arg[4096];int header=0;
 while(fgets(line,sizeof line,f)){op[0]=arg[0]=0;if(sscanf(line,"%63s %4095s",op,arg)<1)continue;
  if(!header){if(strcmp(op,"UJBC")||strcmp(arg,"1"))die("invalid bytecode header");header=1;continue;}
  if(!strcmp(op,"PUSH_NUM")){Value v={0};v.num=strtod(arg,NULL);push(v);}
  else if(!strcmp(op,"PUSH_STR")){Value v={0};v.str=1;size_t n=strlen(arg);if(n/2>=sizeof v.text)die("string too long");for(size_t i=0;i+1<n;i+=2){unsigned x;if(sscanf(arg+i,"%2x",&x)!=1)die("bad string bytecode");v.text[i/2]=(char)x;}v.text[n/2]=0;push(v);}
  else if(!strcmp(op,"LOAD"))push(load(arg));
  else if(!strcmp(op,"STORE"))store(arg,pop());
  else if(!strcmp(op,"PRINT")){Value v=pop();if(v.str)puts(v.text);else printf("%.15g\n",v.num);}
  else if(!strcmp(op,"ADD")||!strcmp(op,"SUB")||!strcmp(op,"MUL")||!strcmp(op,"DIV")){Value b=pop(),a=pop(),r={0};numeric(a);numeric(b);if(!strcmp(op,"ADD"))r.num=a.num+b.num;else if(!strcmp(op,"SUB"))r.num=a.num-b.num;else if(!strcmp(op,"MUL"))r.num=a.num*b.num;else{if(b.num==0)die("division by zero");r.num=a.num/b.num;}push(r);}
  else if(!strcmp(op,"HALT")){fclose(f);return 0;}
  else {fprintf(stderr,"UJVM: unknown instruction '%s'\n",op);return 1;}
 }
 fclose(f);if(!header)die("empty bytecode");return 0;
}