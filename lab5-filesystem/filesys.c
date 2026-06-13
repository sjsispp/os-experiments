#include"init.h"

int main(){
    char cmd[11][10] = {
        "mkdir", "rmdir", "ls", "cd", "create",
        "rm", "open", "close", "write", "read",
        "exit"
    };
    char command[30], *sp;
    int cmd_idx, i;
    printf("************* file system ***************\n");
    printf("available commands:");
    for (i = 0; i < 11; i++) {
        printf(" %s", cmd[i]);
    }
    printf("\n");
    startsys();
    while(1){
        printf("%s> ", openfilelist[currfd].dir);
        if (fgets(command, sizeof(command), stdin) == NULL) {
            puts("");
            exitsys();
            return 0;
        }
        command[strcspn(command, "\n")] = '\0';
        cmd_idx = -1;
        if (strcmp(command, "") == 0) {
            printf("\n");
            continue;
        }
        sp = strtok(command, " ");
        if (sp == NULL) {
            continue;
        }
        for (i = 0; i < 13; i++) {
            if (strcmp(sp, cmd[i]) == 0) {
                cmd_idx = i;
                break;
            }
        }
        switch(cmd_idx){
            case 0:
                sp = strtok(NULL, " ");
                if(sp != NULL){
                    my_mkdir(sp);
                }else{
                    printf("mkdir error\n");
                }
                break;
            case 1: 
                sp = strtok(NULL, " ");
                if(sp != NULL){
                    my_rmdir(sp);
                }else{
                    printf("rmdir error\n");
                }
                break;
            case 2:
                my_ls();
                break;
            case 3:
                sp = strtok(NULL, " ");
                if (sp != NULL)
                    my_cd(sp);
                else
                    printf("cd error\n");
                break;
            case 4: 
                sp = strtok(NULL, " ");
                if (sp != NULL)
                    my_create(sp);
                else
                    printf("create error\n");
                break;
            case 5: 
                sp = strtok(NULL, " ");
                if (sp != NULL)
                    my_rm(sp);
                else
                    printf("rm error\n");
                break;
            case 6: 
                sp = strtok(NULL, " ");
                if (sp != NULL)
                    my_open(sp);
                else
                    printf("open error\n");
                break;
            case 7: 
                if (openfilelist[currfd].attribute == 1)
                    my_close(currfd);
                else
                    printf("there is not openning file\n");
                break;
            case 8: 
                if (openfilelist[currfd].attribute == 1)
                    my_write(currfd);
                else
                    printf("please open file first, then write\n");
                break;
            case 9: 
                if (openfilelist[currfd].attribute == 1)
                    my_read(currfd);
                else
                    printf("please open file first, then read\n");
                break;
            case 10: 
                exitsys();
                printf("**************** exit file system ****************\n");
                return 0;
                break;
            default:
                printf("wrong command: %s\n", command);
                break;
        }
    }
    return 0;
}