/* prog4_classify_words.c
   Usage: echo "int x = 5;" | ./prog4_classify_words
*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
int is_kw(const char *w){
    const char *kw[]={"int","float","return","char","for","while","if","else","break",NULL};
    for(int i=0;kw[i];i++) if(strcmp(kw[i],w)==0) return 1;
    return 0;
}
int is_number(const char *s){
    int i=0,dot=0;
    if(s[0]=='\0') return 0;
    if(s[0]=='+'||s[0]=='-') i++;
    for(;s[i];i++){
        if(s[i]=='.'){ if(dot) return 0; dot=1; continue; }
        if(!isdigit((unsigned char)s[i])) return 0;
    }
    return 1;
}
int main(){
    char line[1024];
    if(!fgets(line,sizeof(line),stdin)){ return 0; }
    char *p=line;
    char tok[256]; int t=0;
    while(*p){
        if(isalnum((unsigned char)*p) || *p=='_' || *p=='.' || *p=='+' || *p=='-'){
            tok[t++]=*p++;
        } else {
            if(t){ tok[t]=0;
                if(is_kw(tok)) printf("%s -> keyword\n",tok);
                else if(is_number(tok)) printf("%s -> constant\n",tok);
                else printf("%s -> identifier\n",tok);
                t=0;
            }
            p++;
        }
    }
    if(t){ tok[t]=0;
        if(is_kw(tok)) printf("%s -> keyword\n",tok);
        else if(is_number(tok)) printf("%s -> constant\n",tok);
        else printf("%s -> identifier\n",tok);
    }
    return 0;
}
