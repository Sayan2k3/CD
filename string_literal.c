/* prog7_string_literals.c
   Usage: ./prog7_string_literals source.c
*/
#include <stdio.h>

int main(int argc,char**argv){
    if(argc<2){ printf("Usage: %s source.c\n",argv[0]); return 1;}
    FILE *f=fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    int c; int in_str=0;
    char buf[4096]; int bi=0;
    while((c=fgetc(f))!=EOF){
        if(c=='"' && (bi==0 || buf[bi-1]!='\\')){
            if(!in_str){ in_str=1; bi=0; buf[bi++]='"'; }
            else { buf[bi++]='"'; buf[bi]=0; printf("%s\n",buf); in_str=0; bi=0; }
        } else if(in_str){
            buf[bi++]=c;
        }
    }
    fclose(f);
    return 0;
}
