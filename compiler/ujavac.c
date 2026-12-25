#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef enum { T_EOF,T_ID,T_NUM,T_STR,T_LP,T_RP,T_LB,T_RB,T_SEMI,T_EQ,T_PLUS,T_MINUS,T_STAR,T_SLASH,T_BAD } Kind;
typedef struct {Kind k;char s[512];int line;} Token;
static char *src;static size_t pos;static int line_no=1;static Token t;static FILE*out;
static void next(void){
 while(src[pos]&&isspace((unsigned char)src[pos])){if(src[pos]=='\n')line_no++;pos++;}
 if(src[pos]=='/'&&src[pos+1]=='/'){while(src[pos]&&src[pos]!='\n')pos++;next();return;}
 t.line=line_no;t.s[0]=0;char c=src[pos];if(!c){t.k=T_EOF;return;}
 if(isalpha((unsigned char)c)||c=='_'){size_t n=0;while(isalnum((unsigned char)src[pos])||src[pos]=='_'){if(n<510)t.s[n++]=src[pos];pos++;}t.s[n]=0;t.k=T_ID;return;}
 if(isdigit((unsigned char)c)){size_t n=0;while(isdigit((unsigned char)src[pos])||src[pos]=='.'){if(n<510)t.s[n++]=src[pos];pos++;}t.s[n]=0;t.k=T_NUM;return;}
 if(c=='"'){pos++;size_t n=0;while(src[pos]&&src[pos]!='"'){char x=src[pos++];if(x=='\\'&&src[pos]){char e=src[pos++];x=e=='n'?'\n':e=='t'?'\t':e;}if(n<510)t.s[n++]=x;}if(src[pos]!='"'){t.k=T_BAD;return;}pos++;t.s[n]=0;t.k=T_STR;return;}
 pos++;switch(c){case'(':t.k=T_LP;break;case')':t.k=T_RP;break;case'{':t.k=T_LB;break;case'}':t.k=T_RB;break;case';':t.k=T_SEMI;break;case'=':t.k=T_EQ;break;case'+':t.k=T_PLUS;break;case'-':t.k=T_MINUS;break;case'*':t.k=T_STAR;break;case'/':t.k=T_SLASH;break;default:t.k=T_BAD;}
}
static void fail(const char*m){fprintf(stderr,"UJAVAC:%d: %s near '%s'\n",t.line,m,t.s);exit(1);}
static int accept(Kind k){if(t.k==k){next();return 1;}return 0;}
static void need(Kind k,const char*m){if(!accept(k))fail(m);}
static void expr(void);
static void primary(void){
 if(t.k==T_NUM){fprintf(out,"PUSH_NUM %s\n",t.s);next();return;}
 if(t.k==T_STR){fputs("PUSH_STR ",out);for(unsigned char*p=(unsigned char*)t.s;*p;p++)fprintf(out,"%02X",*p);fputc('\n',out);next();return;}
 if(t.k==T_ID){char name[512];strcpy(name,t.s);next();if(!strcmp(name,"true")||!strcmp(name,"false")){fprintf(out,"PUSH_NUM %d\n",!strcmp(name,"true"));return;}fprintf(out,"LOAD %s\n",name);return;}
 if(accept(T_LP)){expr();need(T_RP,"expected ')'");return;}fail("expected expression");
}
static void unary(void){if(accept(T_MINUS)){fprintf(out,"PUSH_NUM 0\n");unary();fputs("SUB\n",out);}else primary();}
static void term(void){unary();while(t.k==T_STAR||t.k==T_SLASH){Kind op=t.k;next();unary();fputs(op==T_STAR?"MUL\n":"DIV\n",out);}}
static void expr(void){term();while(t.k==T_PLUS||t.k==T_MINUS){Kind op=t.k;next();term();fputs(op==T_PLUS?"ADD\n":"SUB\n",out);}}
static int istype(void){return t.k==T_ID&&(!strcmp(t.s,"int")||!strcmp(t.s,"double")||!strcmp(t.s,"string")||!strcmp(t.s,"bool"));}
static void statement(void);
static void block(void){while(t.k!=T_RB&&t.k!=T_EOF)statement();need(T_RB,"expected '}'");}
static void statement(void){
 if(accept(T_SEMI))return;
 if(accept(T_LB)){block();return;}
 if(t.k==T_ID&&!strcmp(t.s,"print")){next();need(T_LP,"expected '(' after print");expr();need(T_RP,"expected ')'");need(T_SEMI,"expected ';'");fputs("PRINT\n",out);return;}
 if(istype()){next();if(t.k!=T_ID)fail("expected variable name");char name[512];strcpy(name,t.s);next();need(T_EQ,"expected '=' in declaration");expr();need(T_SEMI,"expected ';'");fprintf(out,"STORE %s\n",name);return;}
 if(t.k==T_ID){char name[512];strcpy(name,t.s);next();if(accept(T_LB)){block();return;}if(accept(T_EQ)){expr();need(T_SEMI,"expected ';'");fprintf(out,"STORE %s\n",name);return;}fail("expected class body or assignment");}
 fail("unsupported statement");
}
int main(int argc,char**argv){
 if(argc<2||argc>3){fprintf(stderr,"Usage: ujavac input.uj [output.ujc]\n");return 2;}
 FILE*f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 1;}fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);src=calloc((size_t)n+1,1);if(!src){fclose(f);return 1;}if(fread(src,1,(size_t)n,f)!=(size_t)n){perror("read");return 1;}fclose(f);
 char dest[1024];if(argc==3)snprintf(dest,sizeof dest,"%s",argv[2]);else{snprintf(dest,sizeof dest,"%s",argv[1]);char*p=strrchr(dest,'.');if(p)strcpy(p,".ujc");else strcat(dest,".ujc");}
 out=fopen(dest,"w");if(!out){perror(dest);return 1;}fputs("UJBC 1\n",out);next();
 while(t.k!=T_EOF){
  if(t.k==T_BAD)fail("invalid character or unterminated string");
  if(t.k==T_ID&&!strcmp(t.s,"class")){next();continue;}
  if(t.k==T_ID&&!strcmp(t.s,"static")){next();if(t.k==T_ID&&!strcmp(t.s,"void"))next();if(t.k==T_ID&&!strcmp(t.s,"main"))next();need(T_LP,"expected '(' after main");need(T_RP,"expected ')' after main");continue;}
  statement();
 }
 fputs("HALT\n",out);fclose(out);free(src);printf("UJAVA compiled: %s\n",dest);return 0;
}