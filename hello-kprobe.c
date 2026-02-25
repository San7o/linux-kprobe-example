/* SPDX-License-Identifier: GPL-2.0-only */

/*
 * hello-kprobe.c   register a kprobe on do_sys_openat2 and log filename
 *
 * Author:  Giovanni Santini
 * Mail:    giovanni.santini@proton.me
 * Github:  @San7o
*/

#include <linux/module.h>
#include <linux/kprobes.h>

#define MAX_FILENAME_LEN 1024

/* This gets executed before single-stepping the probed instruction */
static int hello_kprobe_pre_handler(struct kprobe *p, struct pt_regs *regs)
{
  const char __user * user_filename =
    (const char __user*) regs_get_kernel_argument(regs, 1); /* regs start at 0 */
  if (!user_filename)
  {
    printk(KERN_ERR "Kprobe: error reading filename in pre handler\n");
    return -1;
  }

  char filename[MAX_FILENAME_LEN] = {0};
  long ret = raw_copy_from_user(filename, user_filename,
                                MAX_FILENAME_LEN);
  if (ret < 0)
  {
    printk(KERN_ERR "Kprobe: error copying filename\n");
    return -1;
  }
  
  printk(KERN_INFO "Kprobe: intercepted access to %s\n", filename);

  return 0;
}

/* This gets executed after single-stepping the probed instruction */
static void hello_kprobe_post_handler(struct kprobe *kprobe,
                                      struct pt_regs *regs,
                                      unsigned long flags)
{
  /* does nothing */
}

struct kprobe kp = (struct kprobe) {
  /* static int do_sys_openat2(int dfd, const char __user *filename,
                               struct open_how *how) */
  .symbol_name  = "do_sys_openat2",
  .pre_handler  = hello_kprobe_pre_handler,
  .post_handler = hello_kprobe_post_handler,
};

static int __init hello_kprobe_init(void)
{
  printk(KERN_INFO "Kprobe: Hello, kprobe!\n");

  int ret = register_kprobe(&kp);
  if (ret < 0)
  {
    printk(KERN_ERR "Kprobe: error registering kprobe\n");
    return -1;
  }

  /* disable_kprobe(&kp); */
  /* enable_kprobe(&kp); */
  
  return 0;
}

static void __exit hello_kprobe_cleanup(void)
{
  unregister_kprobe(&kp);
  printk(KERN_INFO "Kprobe: unregistered");
}

module_init(hello_kprobe_init);
module_exit(hello_kprobe_cleanup);

MODULE_AUTHOR("Giovanni Santini");
MODULE_DESCRIPTION("kprobe example");
MODULE_LICENSE("GPL v2");
