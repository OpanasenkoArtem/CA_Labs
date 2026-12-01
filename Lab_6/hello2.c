#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/bug.h>
#include "hello.h"

MODULE_AUTHOR("Artem Opanasenko");
MODULE_DESCRIPTION("Lab 6");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);

static int __init hello2_init(void)
{
  unsigned int i;
  BUG_ON(count == 0 || count > 10);

  for (i = 0; i < count; i++)
    print_hello();

  return 0;
}

static void __exit hello2_exit(void)
{
  pr_info("hello2 unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
