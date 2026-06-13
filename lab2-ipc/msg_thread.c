#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MSG_SIZE 128

struct msgbuf {
    long mtype;
    char mtext[MSG_SIZE];
};

int msgid;

void *sender_thread(void *arg)
{
    struct msgbuf msg;

    msg.mtype = 1;

    strcpy(msg.mtext,
           "Hello from sender thread via message queue!");

    printf("[Sender] 发送消息: %s\n", msg.mtext);

    if (msgsnd(msgid,
               &msg,
               sizeof(msg.mtext),
               0) == -1) {
        perror("msgsnd");
        pthread_exit(NULL);
    }

    pthread_exit(NULL);
}

void *receiver_thread(void *arg)
{
    struct msgbuf msg;

    if (msgrcv(msgid,
               &msg,
               sizeof(msg.mtext),
               1,
               0) == -1) {
        perror("msgrcv");
        pthread_exit(NULL);
    }

    printf("[Receiver] 接收到消息: %s\n",
           msg.mtext);

    pthread_exit(NULL);
}

int main()
{
    pthread_t sender;
    pthread_t receiver;

    key_t key = ftok(".", 'A');

    if (key == -1) {
        perror("ftok");
        exit(EXIT_FAILURE);
    }

    msgid = msgget(key,
                   IPC_CREAT | 0666);

    if (msgid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    printf("消息队列创建成功，ID=%d\n", msgid);

    if (pthread_create(&receiver,
                       NULL,
                       receiver_thread,
                       NULL) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    sleep(1);

    if (pthread_create(&sender,
                       NULL,
                       sender_thread,
                       NULL) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    pthread_join(sender, NULL);
    pthread_join(receiver, NULL);

    msgctl(msgid,
           IPC_RMID,
           NULL);

    printf("消息队列已删除\n");

    return 0;
}
