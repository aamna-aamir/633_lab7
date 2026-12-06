// CPS633 Lab07 Task 3.2
// Aamna, Maarya, Rory, Umar

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define NUM_USERS 5
#define NUM_FILES 6

#define SALES 0
#define TECHNICAL 1
#define MANAGER 2

// RBAC matrix: rows = roles, columns = files
// Replace Sales and Technical permissions with your intended role permissions.
char rbac[3][6][4] = {
    {"rw", "", "rw", "rw", "", ""},   // Sales
    {"rx", "", "", "r", "r", ""},     // Technical Staff
    {"rwx", "rwx", "rwx", "rwx", "rwx", "rwx"} // Manager
};

// Store each user's assigned role
int userRoles[NUM_USERS] = {-1, -1, -1, -1, -1};

// Assign users to roles
void assignRole(int usr, int role) {

    if (usr < 1 || usr > NUM_USERS || role < 0 || role > 2) {
        printf("Invalid user or role.\n");
        return;
    }

    // Only one manager allowed
    if (role == MANAGER) {
        for (int i = 0; i < NUM_USERS; i++) {
            if (userRoles[i] == MANAGER && i != usr - 1) {
                printf("A manager has already been assigned.\n");
                return;
            }
        }
    }

    userRoles[usr - 1] = role;
    printf("User %d assigned successfully.\n", usr);
}

// Check access permissions
void checkAccess(int usr, int fil, char *req) {

    if (usr < 1 || usr > NUM_USERS || fil < 1 || fil > NUM_FILES) {
        printf("Invalid user or file.\n");
        return;
    }

    int role = userRoles[usr - 1];

    if (role == -1) {
        printf("User has no assigned role.\n");
        return;
    }

    char *rts = rbac[role][fil - 1];

    if (strlen(rts) == 0)
        rts = "x";

    // Check every requested permission
    bool ok = true;

    for (int i = 0; i < (int)strlen(req); i++) {
        if (strchr("rwx", req[i]) == NULL) {
            printf("Invalid access request.\n");
            return;
        }

        if (strchr(rts, req[i]) == NULL)
            ok = false;
    }

    if (ok)
        printf("Your '%s' access request to the file '%d' is granted\n", req, fil);
    else
        printf("You only have '%s' access rights to the file '%d'\n", rts, fil);
}

// Display permissions for every role
void showTable() {

    char *roles[] = {"Sales", "Technical Staff", "Manager"};

    for (int r = 0; r < 3; r++) {
        printf("%s:\n", roles[r]);

        for (int f = 0; f < NUM_FILES; f++) {
            if (strlen(rbac[r][f]) > 0)
                printf("File %d: %s\n", f + 1, rbac[r][f]);
            else
                printf("File %d: x\n", f + 1);
        }
    }
}

int main() {

    int opt, usr, role, fil;
    char acc[4];

    // Assign users to roles
    assignRole(1, SALES);
    assignRole(2, SALES);
    assignRole(3, TECHNICAL);
    assignRole(4, TECHNICAL);
    assignRole(5, MANAGER);

    showTable();

    while (true) {

        printf("\n1=check  2=quit: ");
        scanf("%d", &opt);

        if (opt == 1) {
            printf("user file access: ");
            scanf("%d %d %3s", &usr, &fil, acc);

            checkAccess(usr, fil, acc);
        }
        else {
            break;
        }
    }

    return 0;
}
