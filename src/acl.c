// CPS633 Lab 7 - Part 3.1

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// matrix with permissions, x is files, y is users
char acl[5][6][4] = {
    {"rwx","rwx","rwx","rwx","rwx","rwx"},
    {"rw", "",   "rx", "",   "r",  ""   },
    {"",   "",   "rw", "rw", "",   ""   },
    {"rx", "",   "",   "r",  "r",  ""   },
    {"",   "rwx","",   "r",  "",   "r"  }
};

//check the req
void checkAccess(int usr, int fil, char *req){
    int u = usr - 1;
    int f = fil - 1;

     char *rts;
    if (strlen(acl[u][f]) > 0)
        rts = acl[u][f];

    else
        rts = "x";

    //check evrey right
    bool ok = true;
    for (int i = 0; i < (int)strlen(req); i++){
        if (strchr(rts, req[i]) == NULL)
            ok = false;
    }

    if (ok)
        printf("Your '%s' access request to the file '%d' is granted\n", req, fil);
    else
        printf("You only have '%s' access rights to the file '%d'\n", rts, fil);
}   

//print who has what rights for every file
void showTable(){
    for (int f = 0; f < 6; f++){
        printf("File %d:\n", f+1);
        for (int u = 0; u < 5; u++){
            if (strlen(acl[u][f]) > 0)
                printf("users %d: %s\n", u+1, acl[u][f]);
        }
        printf("x\n");
    }
} 

int main(){
    int opt;
    int usr;
    int fil;
    char acc[4];

    showTable();

    while (true){
        printf("\n1=check  2=edit  3=quit: ");
        scanf("%d", &opt);

        //checking perms
        if (opt == 1){
            printf("user file access: ");
            scanf("%d %d %3s", &usr, &fil, acc);
            checkAccess(usr, fil, acc);
        }
        //changing perms
        else if (opt == 2){
            printf("user file rights: ");
            scanf("%d %d %3s", &usr, &fil, acc);
            strcpy(acl[usr-1][fil-1], acc);   
            printf("Updated:\n");
            showTable();
        }
        else break;
    }
    return 0;
}