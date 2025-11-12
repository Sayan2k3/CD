/* prog11_preprocessor.c
   Usage: ./prog11_preprocessor source.c
*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"Usage: %s source.c\n",argv[0]); return 1;}
    FILE* f=fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    char line[1024];
    while(fgets(line,sizeof(line),f)){
        char *p=line;
        while(isspace((unsigned char)*p)) p++;
        if(*p=='#') printf("%s", line);
    }
    fclose(f);
    return 0;
}
