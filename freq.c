/* prog14_char_frequency.c
   Usage: ./prog14_char_frequency source.c
*/
#include <stdio.h>
#include <ctype.h>

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"Usage: %s source.c\n",argv[0]); return 1;}
    FILE *f = fopen(argv[1],"r"); if(!f){ perror("fopen"); return 1;}
    long freq[256]={0};
    int c;
    while((c=fgetc(f))!=EOF) freq[(unsigned char)c]++;
    for(int i=0;i<256;i++){
        if(freq[i]>0){
            if(isprint(i)) printf("'%c' : %ld\n", i, freq[i]);
            else printf("0x%02X : %ld\n", i, freq[i]);
        }
    }
    fclose(f);
    return 0;
}
