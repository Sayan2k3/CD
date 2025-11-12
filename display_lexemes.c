/* prog3_lexemes.c
   Usage: ./prog3_lexemes source.c
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(int argc,char**argv){
    if(argc<2){ printf("Usage: %s source.c\n",argv[0]); return 1;}
    FILE* f = fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    int c; char tok[256]; int t=0; int first=1;
    while((c=fgetc(f))!=EOF){
        if(isalnum(c) || c=='_' || c=='.'){
            tok[t++]=c;
        } else {
            if(t){ tok[t]=0; if(!first) printf(", "); printf("%s",tok); first=0; t=0; }
            if(isspace(c)) continue;
            // handle two-char operators
            int d=fgetc(f);
            if(d!=EOF){
                if((c=='=' && d=='=') || (c=='!' && d=='=') || (c=='<' && d=='=') || (c=='>' && d=='=') ||
                   (c=='&' && d=='&') || (c=='|' && d=='|')){
                    if(!first) printf(", "); printf("%c%c",c,d); first=0;
                } else {
                    ungetc(d,f);
                    if(!first) printf(", "); printf("%c",c); first=0;
                }
            } else {
                if(!first) printf(", "); printf("%c",c); first=0;
            }
        }
    }
    if(t){ tok[t]=0; if(!first) printf(", "); printf("%s",tok); }
    printf("\n");
    fclose(f);
    return 0;
}
