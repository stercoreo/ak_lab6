#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("Lab 6 Task 1: Fault Injection");

struct hello_event {
    struct list_head list;
    ktime_t time_start;
    ktime_t time_end;
};

static LIST_HEAD(hello_list_head);

void print_hello(unsigned int current_idx)
{
    struct hello_event *new_node;

    /* * II. Примусове внесення помилки 
     * На 3-му виклику імітуємо, що kmalloc повернув NULL
     */
    if (current_idx == 3) {
        pr_warn("hello1: Simulating kmalloc failure for index %u!\n", current_idx);
        new_node = NULL;
    } else {
        new_node = kmalloc(sizeof(*new_node), GFP_KERNEL);
    }

    /* Стандартна перевірка - вона має спрацювати для 3-го разу */
    if (!new_node) {
        pr_err("hello1: Failed to allocate memory (idx=%u)\n", current_idx);
        return;
    }

    new_node->time_start = ktime_get();
    pr_info("Hello, world! (call %u)\n", current_idx);
    new_node->time_end = ktime_get();

    list_add_tail(&new_node->list, &hello_list_head);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("hello1: Loaded.\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct hello_event *entry, *tmp;
    list_for_each_entry_safe(entry, tmp, &hello_list_head, list) {
        list_del(&entry->list);
        kfree(entry);
    }
    pr_info("hello1: Unloaded.\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
