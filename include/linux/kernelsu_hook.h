#ifndef _LINUX_KERNELSU_HOOK_H
#define _LINUX_KERNELSU_HOOK_H

#include <linux/compiler_types.h>

struct filename;
struct stat;
struct stat64;

int ksu_handle_execveat(int *fd, struct filename **filename, void *argv,
			void *envp, int *flags);

#ifdef CONFIG_KSU_SUSFS
int ksu_handle_faccessat(int *dfd, struct filename **filename, int *mode,
			 int *flags);
int ksu_handle_stat(int *dfd, struct filename **filename, int *flags);
#else
int ksu_handle_faccessat(int *dfd, const char __user **filename, int *mode,
			 int *flags);
int ksu_handle_stat(int *dfd, const char __user **filename, int *flags);
#endif

void ksu_handle_newfstat_ret(unsigned int *fd,
			     struct stat __user **statbuf_ptr);
void ksu_handle_fstat64_ret(unsigned long *fd,
			     struct stat64 __user **statbuf_ptr);
int ksu_handle_sys_reboot(int magic1, int magic2, unsigned int cmd,
			  void __user **arg);

#endif
