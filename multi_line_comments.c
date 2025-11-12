/* prog13_multiline_comments.c
   Usage: ./prog13_multiline_comments source.c
*/
#include <stdio.h>
#include <string.h>

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"Usage: %s source.c\n",argv[0]); return 1;}
    FILE *f=fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    int c; int found=0;
    while((c=fgetc(f))!=EOF){
        if(c=='/'){
            int d=fgetc(f);
            if(d=='*'){
                found=1;
                putchar('/');
                putchar('*');
                int prev=0;
                while((c=fgetc(f))!=EOF){
                    putchar(c);
                    if(prev=='*' && c=='/') break;
                    prev=c;
                }
                putchar('\n');
            } else if(d!=EOF) ungetc(d,f);
        }
    }
    if(!found) printf("No multi-line comments found.\n");
    fclose(f);
    return 0;
}
