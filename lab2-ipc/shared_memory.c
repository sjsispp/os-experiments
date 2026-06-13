#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>

#define SHM_SIZE 1024

int main()
{
    int shmid;
    pid_t pid;
    char *shmaddr;

    key_t key = ftok(".", 'S');

    if (key == -1) {
        perror("ftok");
        exit(EXIT_FAILURE);
    }

    shmid = shmget(
        key,
        SHM_SIZE,
        IPC_CREAT | 0666
    );

    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    printf("[main] 共享内存创建成功，shmid=%d\n", shmid);

    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        shmaddr = (char *)shmat(
            shmid,
            NULL,
            0
        );

        if (shmaddr == (char *)-1) {
            perror("shmat");
            exit(EXIT_FAILURE);
        }

        strcpy(
            shmaddr,
            "Hello from parent process via shared memory!"
        );

        printf(
            "[parent] 写入共享内存: %s\n",
            shmaddr
        );

        wait(NULL);

        shmdt(shmaddr);

        shmctl(
            shmid,
            IPC_RMID,
            NULL
        );

        printf(
            "[parent] 共享内存已删除\n"
        );
    }
    else {
        sleep(1);

        shmaddr = (char *)shmat(
            shmid,
            NULL,
            0
        );

        if (shmaddr == (char *)-1) {
            perror("shmat");
            exit(EXIT_FAILURE);
        }

        printf(
            "[child] 读取共享内存内容: %s\n",
            shmaddr
        );

        shmdt(shmaddr);

        exit(EXIT_SUCCESS);
    }

    return 0;
}
