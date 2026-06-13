#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_LINE   1024  /* 命令行最大长度 */
#define MAX_ARGS   64    /* 最大参数个数   */

/* ── 解析命令行，填充 argv，返回参数个数，background=1 表示后台 ── */
int parse(char *line, char *argv[], int *background) {
    int argc = 0;
    *background = 0;
    char *token = strtok(line, " \t\n");
    while (token != NULL && argc < MAX_ARGS - 1) {
        argv[argc++] = token;
        token = strtok(NULL, " \t\n");
    }
    argv[argc] = NULL;
    /* 检查末尾是否有 & */
    if (argc > 0 && strcmp(argv[argc - 1], "&") == 0) {
        *background = 1;
        argv[--argc] = NULL;
    }
    return argc;
}

int main(void) {
    char  line[MAX_LINE];
    char *argv[MAX_ARGS];
    int   background;

    while (1) {
        /* 打印提示符 */
        printf("mysh> ");
        fflush(stdout);

        /* 读取一行输入 */
        if (fgets(line, sizeof(line), stdin) == NULL) {
            putchar('\n');
            break;
        }

        int argc = parse(line, argv, &background);
        if (argc == 0) continue;   /* 空行 */

        /* ── 内置命令 ── */
        if (strcmp(argv[0], "exit") == 0) break;

        if (strcmp(argv[0], "cd") == 0) {
            const char *dir = argv[1] ? argv[1] : getenv("HOME");
            if (chdir(dir) != 0)
                perror("cd");
            continue;
        }

        /* ── 外部命令：fork + execvp ── */
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        }

        if (pid == 0) {               /* 子进程 */
            execvp(argv[0], argv);
            perror(argv[0]);          /* execvp 失败才会返回 */
            exit(127);
        }

        /* 父进程 */
        if (!background) {
            int status;
            waitpid(pid, &status, 0); /* 前台：等待子进程 */
        } else {
            printf("[后台] pid=%d\n", pid);
        }
    }

    printf("bye.\n");
    return 0;
}
