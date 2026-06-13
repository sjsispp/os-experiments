# OS Experiments

操作系统课程实验代码（Linux 内核模块 / 进程间通信 / 文件系统模拟）。

## 结构

```
.
├── lab1-kthread/              实验1：Linux 内核模块
│   ├── list_kthreads/         遍历并打印所有内核线程信息
│   └── list_kthreads_family/  查询指定 PID 进程的父进程、兄弟进程和子进程
├── lab2-ipc/                  实验2：进程间通信
│   ├── myshell.c              简易 Shell（支持后台运行、cd、exit）
│   ├── pipe.c                 匿名管道父子进程通信
│   ├── shared_memory.c        共享内存 IPC
│   └── msg_thread.c           消息队列 + 多线程
└── lab5-filesystem/           实验5：FAT 文件系统模拟
    ├── init.h / init.c        文件系统核心实现
    └── filesys.c              交互式命令行入口
```

## 编译 & 运行

### 实验1（需要 Linux 内核头文件）

```bash
cd lab1-kthread/list_kthreads
make
sudo insmod list_kthreads.ko
dmesg | tail -30
sudo rmmod list_kthreads

# 指定 PID 查询进程家族
cd ../list_kthreads_family
make
sudo insmod list_kthreads_family_with_pid.ko pid=<PID>
dmesg | tail -20
sudo rmmod list_kthreads_family_with_pid
```

### 实验2

```bash
cd lab2-ipc
make
./myshell          # 简易 Shell
./pipe             # 管道通信
./shared_memory    # 共享内存
./msg_thread       # 消息队列
```

### 实验5

```bash
cd lab5-filesystem
make
./filesys
# 支持命令: mkdir rmdir ls cd create rm open close write read exit
```
