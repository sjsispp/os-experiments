#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched/signal.h>

static int __init list_kthreads_init(void)
{
    struct task_struct *task;

    printk(KERN_INFO "Listing all kernel threads:\n");

    for_each_process(task) {
        if (task->mm == NULL) {
            printk(KERN_INFO
                "Name: %-20s PID: %-5d State: %-5ld Prio: %-5d Parent PID: %-5d\n",
                task->comm,
                task->pid,
                task->stats,
                task->prio,
                task->real_parent->pid
            );
        }
    }

    return 0;
}

static void __exit list_kthreads_exit(void)
{
    printk(KERN_INFO "Module removed.\n");
}

module_init(list_kthreads_init);
module_exit(list_kthreads_exit);

MODULE_LICENSE("GPL");
