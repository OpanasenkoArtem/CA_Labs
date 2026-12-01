#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include "hello.h"

MODULE_AUTHOR("Artem Opanasenko");
MODULE_DESCRIPTION("Lab 6");
MODULE_LICENSE("Dual BSD/GPL");

struct event_item {
  struct list_head list;
  ktime_t start_time;
  ktime_t end_time;
};

static LIST_HEAD(event_list);

void print_hello(void)
{
  static int call_count = 0;
  struct event_item *item;

  call_count++;
  if (call_count == 5)
    item = NULL;
  else
    item = kmalloc(sizeof(*item), GFP_KERNEL);Z
  item->start_time = ktime_get();
  pr_info("Hello, world!\n");
  item->end_time = ktime_get();

  list_add_tail(&item->list, &event_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
  pr_info("hello1 loaded\n");
  return 0;
}

static void __exit hello1_exit(void)
{
  struct event_item *item, *tmp;

  list_for_each_entry_safe(item, tmp, &event_list, list) {
    pr_info("Duration: %lld ns\n",
      ktime_to_ns(ktime_sub(item->end_time, item->start_time)));
    list_del(&item->list);
    kfree(item);
  }
  pr_info("hello1 unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
