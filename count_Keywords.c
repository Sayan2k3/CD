/* prog1_count_tokens.c
   Usage: ./prog1_count_tokens source.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const char *keywords[] = {"printf","scanf","int","float","char","for","while","if","else","break", NULL};

int is_keyword(const char *w){
    for(int i=0; keywords[i]; ++i) if(strcmp(w, keywords[i])==0) return 1;
    return 0;
}

int main(int argc,char**argv){
    if(argc<2){ printf("Usage: %s source.c\n",argv[0]); return 1;}
    FILE *f=fopen(argv[1],"r");
    if(!f){ perror("fopen"); return 1;}
    int c;
    char token[256]; int ti=0;
    long kw=0, id=0, ops=0, nums=0, specs=0;
    while((c=fgetc(f))!=EOF){
        if(isalpha(c) || c=='_'){
            ti=0; token[ti++]=c;
            while((c=fgetc(f))!=EOF && (isalnum(c)||c=='_')) token[ti++]=c;
            token[ti]=0;
            if(is_keyword(token)) kw++; else id++;
            if(c==EOF) break;
            ungetc(c,f);
        } else if(isdigit(c)){
            ti=0; token[ti++]=c;
            int dot=0;
            while((c=fgetc(f))!=EOF && (isdigit(c) || (c=='.' && !dot))) { if(c=='.') dot=1; token[ti++]=c; }
            token[ti]=0; nums++;
            if(c==EOF) break; ungetc(c,f);
        } else {
            if(isspace(c)) continue;
            // two-char operators
            int c2 = fgetc(f);
            if(c2!=EOF){
                if((c=='=' && c2=='=') || (c=='!' && c2=='=') || (c=='<' && c2=='=') ||
                   (c=='>' && c2=='=') || (c=='&' && c2=='&') || (c=='|' && c2=='|')){
                    ops++;
                } else {
                    ungetc(c2,f);
                    // single char operator or special
                    if(strchr("+-*/%=",c)) ops++;
                    else specs++;
                }
            } else {
                if(strchr("+-*/%=",c)) ops++; else specs++;
            }
        }
    }
    fclose(f);
    printf("Keywords: %ld\nIdentifiers: %ld\nOperators: %ld\nNumbers: %ld\nSpecial symbols: %ld\n", kw,id,ops,nums,specs);
    return 0;
}
