/* prog9_valid_identifier.c
   Usage: ./prog9_valid_identifier _count1
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>
const char *kw[] = {"auto","break","case","char","const","continue","default","do","double","else","enum","extern","float","for","goto","if","int","long","register","return","short","signed","sizeof","static","struct","switch","typedef","union","unsigned","void","volatile","while", NULL};
int is_keyword(const char *s){ for(int i=0; kw[i]; i++) if(strcmp(kw[i],s)==0) return 1; return 0; }
int main(int argc,char**argv){
    if(argc<2){ printf("Usage: %s identifier\n",argv[0]); return 1;}
    char *s=argv[1];
    if(is_keyword(s)){ printf("%s -> Invalid (keyword)\n", s); return 0; }
    if(!(isalpha((unsigned char)s[0])||s[0]=='_')){ printf("%s -> Invalid (must start with letter or _)\n", s); return 0; }
    for(int i=1;s[i];i++) if(!(isalnum((unsigned char)s[i])||s[i]=='_')){ printf("%s -> Invalid (bad character)\n", s); return 0; }
    printf("%s -> Valid identifier\n", s);
    return 0;
}
