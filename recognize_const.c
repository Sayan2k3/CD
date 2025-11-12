/* prog6_constants_recognize.c
   Usage: echo "int x = 45; float y = 4.5; char c = 'a';" | ./prog6_constants_recognize
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int is_int(const char *s){
    if(!*s) return 0;
    int i=0; if(s[i]=='+'||s[i]=='-') i++;
    for(;s[i];i++) if(!isdigit((unsigned char)s[i])) return 0;
    return 1;
}
int is_float(const char *s){
    int i=0,dot=0;
    if(!*s) return 0;
    if(s[i]=='+'||s[i]=='-') i++;
    for(;s[i];i++){
        if(s[i]=='.'){ if(dot) return 0; dot=1; continue; }
        if(!isdigit((unsigned char)s[i])) return 0;
    }
    return dot;
}
int main(){
    char line[1024]; if(!fgets(line,sizeof(line),stdin)) return 0;
    char tok[256]; int t=0;
    for(int i=0; line[i]; i++){
        char c=line[i];
        if(isalnum((unsigned char)c) || c=='.' || c=='+' || c=='-' || c=='\'' ){
            tok[t++]=c;
            if(c=='\''){ // char literal
                int j=i+1;
                while(line[j] && line[j]!="'") j++;
            }
        } else {
            if(t){ tok[t]=0;
                if(tok[0]=='\'') printf("Character: %s\n",tok);
                else if(is_float(tok)) printf("Float: %s\n",tok);
                else if(is_int(tok)) printf("Integer: %s\n",tok);
                t=0;
            }
        }
    }
    if(t){ tok[t]=0;
        if(tok[0]=='\'') printf("Character: %s\n",tok);
        else if(is_float(tok)) printf("Float: %s\n",tok);
        else if(is_int(tok)) printf("Integer: %s\n",tok);
    }
    return 0;
}
