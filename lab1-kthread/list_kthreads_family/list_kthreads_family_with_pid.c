#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched/signal.h>
#include <linux/pid.h>

static int pid = 1;
module_param(pid, int, 0644);
MODULE_PARM_DESC(pid, "Process ID");

static int __init proc_family_init(void)
{
    struct task_struct *task;
    struct task_struct *child;
    struct list_head *list;

    task = pid_task(find_vpid(pid), PIDTYPE_PID);
    if (!task) {
        printk(KERN_INFO "No such process with PID=%d\n", pid);
        return -1;
    }

    printk(KERN_INFO "Target Process: %s (PID=%d)\n", task->comm, task->pid);

    if (task->real_parent) {
     /
        printk(KERN_INFO "Parent: %s (PID=%d, State=%u)\n",
               task->real_parent->comm,
               task->real_parent->pid,
               task->real_parent->__state);
    }

    printk(KERN_INFO "Siblings:\n");
  
    list_for_each(list, &task->real_parent->children) {
        struct task_struct *sibling;
        sibling = list_entry(list, struct task_struct, sibling);
        if (sibling->pid != task->pid) {
            
            printk(KERN_INFO "  %s (PID=%d, State=%u)\n",
                   sibling->comm,
                   sibling->pid,
                   sibling->__state);
        }
    }

    printk(KERN_INFO "Children:\n");
    list_for_each(list, &task->children) {
        child = list_entry(list, struct task_struct, sibling);
        
        printk(KERN_INFO "  %s (PID=%d, State=%u)\n",
               child->comm,
               child->pid,
               child->__state);
    }

    return 0;
}

static void __exit proc_family_exit(void)
{
    printk(KERN_INFO "Module removed.\n");
}

module_init(proc_family_init);
module_exit(proc_family_exit);
MODULE_LICENSE("GPL");
