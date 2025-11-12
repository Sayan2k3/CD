/* prog2_remove_comments_ws.c
   Usage: ./prog2_remove_comments_ws source.c > cleaned.c
*/
#include <stdio.h>
#include <stdlib.h>

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"Usage: %s source.c\n",argv[0]); return 1;}
    FILE *f=fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    int c;
    int in_string=0, in_char=0;
    while((c=fgetc(f))!=EOF){
        if(!in_string && !in_char && c=='/'){
            int d=fgetc(f);
            if(d=='/'){ // line comment
                while((c=fgetc(f))!=EOF && c!='\n');
                if(c==EOF) break;
                putchar('\n');
            } else if(d=='*'){ // block comment
                int prev=0;
                while((c=fgetc(f))!=EOF){
                    if(prev=='*' && c=='/') break;
                    prev=c;
                }
            } else {
                putchar('/'); if(d!=EOF) {putchar(d);} else break;
            }
            continue;
        }
        putchar(c);
        if(c=='"') in_string = !in_string;
        if(c=='\'') in_char = !in_char;
    }
    fclose(f);
    // simple whitespace reduction (pipe through tr/sed if needed)
    return 0;
}
