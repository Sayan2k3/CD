/* prog12_keyword_freq.c
   Usage: ./prog12_keyword_freq source.c
*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>

const char *kws[]={"int","return","if","while","for","else","break","char","float","scanf","printf", NULL};

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"Usage: %s source.c\n",argv[0]); return 1;}
    FILE *f=fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    int counts[64]={0};
    char tok[256]; int t=0; int c;
    while((c=fgetc(f))!=EOF){
        if(isalnum(c)||c=='_'){ tok[t++]=c; }
        else {
            if(t){ tok[t]=0;
                for(int i=0;kws[i];i++) if(strcmp(tok,kws[i])==0) counts[i]++;
                t=0;
            }
        }
    }
    if(t){ tok[t]=0; for(int i=0;kws[i];i++) if(strcmp(tok,kws[i])==0) counts[i]++; }
    for(int i=0;kws[i];i++) printf("%s : %d\n", kws[i], counts[i]);
    fclose(f);
    return 0;
}
