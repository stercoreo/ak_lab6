#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("Lab 6 Task 1: BUG_ON test");

static uint hello_count = 1;
module_param(hello_count, uint, 0644);
MODULE_PARM_DESC(hello_count, "Counter");

static int __init hello2_init(void)
{
    int i;
    pr_info("hello2: Loading...\n");

    /* * I. Додайте BUG_ON() замість друку повідомлення 
     * Якщо count > 10, ядро "впаде" (Kernel Oops/Panic)
     */
    if (hello_count > 10) {
        pr_crit("hello2: hello_count is %u > 10. Triggering BUG_ON!\n", hello_count);
        BUG_ON(hello_count > 10);
    }

    for (i = 0; i < hello_count; i++) {
        print_hello(i + 1);
    }

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("hello2: Unloaded.\n");
}

module_init(hello2_init);
module_exit(hello2_exit);

