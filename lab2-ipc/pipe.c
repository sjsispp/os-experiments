#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MSG "Hello from parent process via pipe!"
#define BUF_SIZE 256

int main(void)
{
    int fd[2];
    pid_t pid;
    char buf[BUF_SIZE];
    ssize_t n;

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    printf("[main] 管道创建成功: fd[0]=%d(读) fd[1]=%d(写)\n", fd[0], fd[1]);

    fcntl(fd[1], F_SETFL, O_NONBLOCK);
    int capacity = 0;
    char byte = 'x';
    while (write(fd[1], &byte, 1) == 1)
        capacity++;
    printf("[main] 管道容量: %d 字节\n", capacity);

    char discard[4096];
    fcntl(fd[0], F_SETFL, O_NONBLOCK);
    while (read(fd[0], discard, sizeof(discard)) > 0);
    fcntl(fd[0], F_SETFL, 0);
    fcntl(fd[1], F_SETFL, 0);

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        close(fd[0]);
        printf("[parent] 已关闭读端 fd[0]\n");
        ssize_t len = (ssize_t)strlen(MSG);
        if (write(fd[1], MSG, (size_t)len) != len) {
            perror("write");
            exit(EXIT_FAILURE);
        }
        printf("[parent] 已写入: \"%s\"\n", MSG);
        close(fd[1]);
        printf("[parent] 已关闭写端 fd[1]，等待子进程结束...\n");

        int status;
        wait(&status);

        if (WIFEXITED(status))
            printf("[parent] 子进程退出码: %d\n",
                   WEXITSTATUS(status));
    }
    else {
        close(fd[1]);
        printf("[child] 已关闭写端 fd[1]\n");
        n = read(fd[0], buf, BUF_SIZE - 1);
        if (n == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        buf[n] = '\0';
        printf("[child] 收到消息 (%zd 字节): \"%s\"\n",
               n, buf);
        close(fd[0]);

        exit(EXIT_SUCCESS);
    }
    return 0;
}
