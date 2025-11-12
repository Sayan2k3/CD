/* prog5_categorize_operators.c
   Usage: ./prog5_categorize_operators "a+b==c && d<e"
   or:    ./prog5_categorize_operators source.c
*/
#include <stdio.h>
#include <string.h>

int main(int argc,char**argv){
    char buf[4096]={0};
    if(argc<2){ fprintf(stderr,"Provide input string or filename\n"); return 1;}
    FILE *f = fopen(argv[1],"r");
    if(f){
        fread(buf,1,sizeof(buf)-1,f);
        fclose(f);
    } else {
        strncpy(buf, argv[1], sizeof(buf)-1);
    }
    char *s=buf;
    while(*s){
        if(strncmp(s,"==",2)==0 || strncmp(s,"!=",2)==0 || strncmp(s,"<=",2)==0 || strncmp(s,">=",2)==0){
            printf("Relational: %.*s\n",2,s); s+=2;
        } else if(strncmp(s,"&&",2)==0 || strncmp(s,"||",2)==0 || *s=='!'){
            if(strncmp(s,"&&",2)==0 || strncmp(s,"||",2)==0) { printf("Logical: %.*s\n",2,s); s+=2; }
            else { printf("Logical: !\n"); s++; }
        } else if(strchr("+-*/%",*s)){
            printf("Arithmetic: %c\n",*s); s++;
        } else if(strchr("<>",*s)){
            printf("Relational: %c\n",*s); s++;
        } else s++;
    }
    return 0;
}
