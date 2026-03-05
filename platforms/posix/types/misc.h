#ifndef _NOLIBC_MISC_H
#define _NOLIBC_MISC_H

#include "std.h"
#include "types.h"
#include "socket.h"

/* just define kmem_cache as a non-empty type */
typedef struct kmem_cache {
  char dummy[1];
} kmem_cache;

/*
 * <sys/resource.h>
 */
int getpriority(int which, id_t who);
int setpriority(int which, id_t who, int value);

int getrlimit(int resource, struct rlimit *rlim);
int getrlimit64(int resource, struct rlimit64 *rlim);
int setrlimit(int resource, const struct rlimit *rlim);
int setrlimit64(int resource, const struct rlimit64 *rlim);

int prlimit(pid_t pid, int resource, const struct rlimit *new_limit,
            struct rlimit *old_limit);

/*
 * <sys/types.h>
 * <pwd.h>
 */
struct passwd {
  char *pw_name;   /* username */
  char *pw_passwd; /* user password */
  uid_t pw_uid;    /* user ID */
  gid_t pw_gid;    /* group ID */
  char *pw_gecos;  /* user information */
  char *pw_dir;    /* home directory */
  char *pw_shell;  /* shell program */
};

struct passwd *getpwnam(const char *name);
struct passwd *getpwuid(uid_t uid);
int getpwnam_r(const char *name, struct passwd *pwd, char *buf, size_t buflen,
               struct passwd **result);
int getpwuid_r(uid_t uid, struct passwd *pwd, char *buf, size_t buflen,
               struct passwd **result);
int getpw(uid_t uid, char *dst);

/*
 * <sys/mman.h>
 */
void *mmap(void *addr, size_t len, int prot, int flags, int fildes, off_t off);
void *mmap64(void *addr, size_t len, int prot, int flags, int fildes,
             off64_t off);

/*
 * <linux/kernel.h>
 */
struct sysinfo {
  long uptime;             /* seconds since boot */
  unsigned long loads[3];  /* 1, 5, and 15 minute load averages */
  unsigned long totalram;  /* total usable main memory size */
  unsigned long freeram;   /* available memory size */
  unsigned long sharedram; /* amount of shared memory */
  unsigned long bufferram; /* memory used by buffers */
  unsigned long totalswap; /* total swap space size */
  unsigned long freeswap;  /* swap space still available */
  unsigned short procs;    /* number of current processes */
  unsigned short pad;      /* explicit padding for m68k */
  unsigned long totalhigh; /* total high memory size */
  unsigned long freehigh;  /* available high memory size */
  unsigned int mem_unit;   /* memory unit size in bytes */
  char _f[20 - 2 * sizeof(long) - sizeof(int)]; /* padding: libc5 uses this.. */
};

/*
 * <sys/sysinfo.h>
 */
int sysinfo(struct sysinfo *info);

/*
 * <sys/mount.h>
 */
int umount(const char *target);
int umount2(const char *target, int flags);

/*
 * <fnmatch.h>
 */
int fnmatch(const char *pattern, const char *string, int flags);

/*
 * #include <grp.h>
 */
int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups);

/*
 * #include <strings.h>
 */
int strcasecmp(const char *s1, const char *s2);
int strncasecmp(const char *s1, const char *s2, size_t n);

/*
 * #include <sys/malloc.h>
 */
void *mallocarray(size_t nmemb, size_t size, struct malloc_type *type,
                  int flags);
void *memalign(size_t alignment, size_t size);
void *pvalloc(size_t size);
void *vzalloc(unsigned long size);

/*
 * #include <alloca.h>
 */
void *alloca(size_t size);

/*
 * #include <linux/kernel.h>
 */
int printk(const char *format, ...);

/*
 * #include <linux/slab.h>
 */
void *kzalloc(size_t size, gfp_t flags);
void *kzalloc_node(size_t size, gfp_t flags, int node);
void *kmalloc(size_t size, gfp_t flags);
void *kcalloc(size_t n, size_t size, gfp_t flags);
void *krealloc(const void *p, size_t new_size, gfp_t flags);
void *kmalloc_array(size_t n, size_t size, gfp_t flags);
void *krealloc_array(void *p, size_t new_n, size_t new_size, gfp_t flags);
void *kvmalloc_node(size_t size, gfp_t flags, int node);
void *kmem_cache_alloc(struct kmem_cache *cachep, gfp_t flags);
void *kmem_cache_alloc_node(struct kmem_cache *s, gfp_t gfpflags, int node);
struct kmem_cache *kmem_cache_create(const char *name, unsigned int size,
                                     unsigned int align, slab_flags_t flags,
                                     void (*ctor)(void *));
struct kmem_cache *kmem_cache_create_usercopy(
    const char *name, unsigned int size, unsigned int align, slab_flags_t flags,
    unsigned int useroffset, unsigned int usersize, void (*ctor)(void *));

/*
 * #include <dlfcn.h>
 */
void *dlopen(const char *file, int mode);

/*
 * #include <publib.h>
 */
void *xmalloc(size_t bytes);
void *xrealloc(void *ptr, size_t bytes);

/*
 * #include <sys/socket.h>
 */
int connect(int socket, const struct sockaddr *address, socklen_t address_len);
ssize_t recv(int socket, void *buffer, size_t length, int flags);
ssize_t recvfrom(int socket, void *buffer, size_t length, int flags,
                 struct sockaddr *address, socklen_t *address_len);
int listen(int fd, int n);
int getsockname(int fd, struct sockaddr *address, socklen_t *address_len);
int bind(int fd, const struct sockaddr *address, socklen_t address_len);

/*
 * #include <fcntl.h>
 */
int open(const char *path, int oflag, ...);
int open64(const char *path, int oflag, ...);
int openat(int fd, const char *path, int oflag, ...);
int openat64(int fd, const char *path, int oflag, ...);

#endif
