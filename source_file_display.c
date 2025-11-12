/* prog8_counts.c
   Usage: ./prog8_counts source.c
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"Usage: %s source.c\n",argv[0]); return 1;}
    FILE *f=fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    int lines=0, tokens=0, comments=0;
    int c;
    while((c=fgetc(f))!=EOF){
        if(c=='\n') lines++;
        if(c=='/'){
            int d=fgetc(f);
            if(d=='/'){ comments++; while((c=fgetc(f))!=EOF && c!='\n'); if(c=='\n') lines++; }
            else if(d=='*'){ comments++; int prev=0; while((c=fgetc(f))!=EOF){ if(prev=='*' && c=='/') break; prev=c; if(c=='\n') lines++; } }
            else { if(d!=EOF) ungetc(d,f); }
        } else if(isalnum(c) || c=='_' || c=='.'){
            // token start
            tokens++;
            while((c=fgetc(f))!=EOF && (isalnum(c)||c=='_'||c=='.'));
            if(c==EOF) break; ungetc(c,f);
        }
    }
    fclose(f);
    printf("Total lines: %d\nTotal tokens: %d\nTotal comments: %d\n", lines, tokens, comments);
    return 0;
}
