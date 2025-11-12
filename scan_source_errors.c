/* prog10_lexical_errors.c
   Usage: ./prog10_lexical_errors source.c
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(int argc,char**argv){
    if(argc<2){ printf("Usage: %s source.c\n",argv[0]); return 1;}
    FILE* f=fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    int line=1, c;
    int in_string=0, in_char=0;
    int comment_mode=0; int comment_start_line=0;
    while((c=fgetc(f))!=EOF){
        if(c=='\n') line++;
        if(!in_string && !in_char && !comment_mode && c=='/'){
            int d=fgetc(f);
            if(d=='/'){ // line comment - skip to end
                while((c=fgetc(f))!=EOF && c!='\n');
                if(c=='\n') line++;
            } else if(d=='*'){
                comment_mode=1; comment_start_line=line;
            } else {
                if(d!=EOF) ungetc(d,f);
            }
            continue;
        }
        if(comment_mode){
            if(c=='\n') line++;
            if(c=='*'){
                int d=fgetc(f);
                if(d=='/'){ comment_mode=0; }
                else if(d!=EOF) ungetc(d,f);
            }
            continue;
        }
        if(c=='"'){ in_string=!in_string; }
        else if(c=='\''){ in_char=!in_char; }
        else if(isdigit(c)){
            // possible invalid identifier starting with digit? we need to look for tokens that start with digit followed by letters
            int d;
            long pos = ftell(f);
            char tmp[256]; int ti=0;
            tmp[ti++]=c;
            while((d=fgetc(f))!=EOF && (isalnum(d)||d=='_')) tmp[ti++]=d;
            tmp[ti]=0;
            if(isdigit(tmp[0]) && isalpha(tmp[ti-1])) printf("Line %d: Invalid identifier starting with digit: %s\n", line, tmp);
            if(d!=EOF) ungetc(d,f);
        } else if(isalpha(c) || c=='_'){
            char tok[256]; int ti=0; tok[ti++]=c;
            int d;
            while((d=fgetc(f))!=EOF && (isalnum(d)||d=='_')) tok[ti++]=d;
            tok[ti]=0;
            if(d!=EOF) ungetc(d,f);
        }
    }
    if(in_string) printf("Unclosed string literal (EOF reached)\n");
    if(in_char) printf("Unclosed character literal (EOF reached)\n");
    if(comment_mode) printf("Unfinished comment starting at line %d\n", comment_start_line);
    fclose(f);
    return 0;
}
