#include <stdio.h>
#include <string.h>

struct BOOKS{
    int uniqueID;
    int score;
    int NoAccess;
};

int capacity, Q, added = 0;
struct BOOKS Library[1000];

void ADD(int x , int y){
    int found = 0;
    for(int i = 0; i < added; i++){
        if(Library[i].uniqueID == x){
            Library[i].score = y;
            found = 1; 
            break;
        }
    }
    if(found == 0){
        int min = 0;   
        if(added >= capacity){
            for(int i = 1; i < capacity; i++){
                if(Library[i].NoAccess < Library[min].NoAccess) min = i;
            }
            Library[min].score = y;
            Library[min].uniqueID = x;
            Library[min].NoAccess = 0;
        }
        else{
            Library[added].score = y;
            Library[added].uniqueID = x;
            Library[added].NoAccess = 0;
            added += 1;
        }
    }
}

int Access(int x){    
    for(int i = 0; i < added; i++){
        if(Library[i].uniqueID == x){
        	Library[i].NoAccess += 1;
            return Library[i].score;
        }
    }
    return -1;   
}

int main(){
    scanf("%d %d",&capacity,&Q); 

    char OP[8];
    int x, y;

    for(int i = 0; i < Q; i++){
        scanf("%s", OP);

        if(strcmp(OP, "ADD") == 0) { 
            scanf("%d %d", &x, &y);
            ADD(x, y);
        } 
        else if(strcmp(OP, "ACCESS") == 0) { 
            scanf("%d", &x);
            int result = Access(x);
            printf("%d\n", result);
        }
    }
    return 0;
}
