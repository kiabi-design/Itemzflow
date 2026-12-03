/*
 * Minimal sys/_types.h stub for OpenOrbis toolchain
 * Provides basic system type definitions
 * Original from FreeBSD/PS4 system headers
 */

#ifndef SYS__TYPES_H
#define SYS__TYPES_H

#include <stddef.h>
#include <stdint.h>

// Basic system types
typedef int32_t __int32_t;
typedef uint32_t __uint32_t;
typedef int64_t __int64_t;
typedef uint64_t __uint64_t;
typedef int16_t __int16_t;
typedef uint16_t __uint16_t;
typedef int8_t __int8_t;
typedef uint8_t __uint8_t;

// Standard types
typedef __int32_t __clock_t;
typedef __int64_t __time_t;
typedef __int32_t __suseconds_t;
typedef __int64_t __off_t;
typedef __int64_t __loff_t;
typedef __int64_t __intptr_t;
typedef __uint64_t __uintptr_t;
typedef __int32_t __pid_t;
typedef __uint32_t __uid_t;
typedef __uint32_t __gid_t;
typedef __uint32_t __mode_t;
typedef __int64_t __dev_t;
typedef __uint32_t __ino_t;
typedef __int64_t __blkcnt_t;
typedef __int32_t __blksize_t;
typedef __int64_t __fsblkcnt_t;
typedef __int64_t __fsfilcnt_t;
typedef __uint32_t __nlink_t;
typedef __int64_t __off64_t;
typedef __uint32_t __rlim_t;
typedef __uint32_t __sa_family_t;
typedef __uint32_t __socklen_t;
typedef __uint32_t __id_t;
typedef __int32_t __key_t;
typedef __uint32_t __useconds_t;
typedef __int32_t __timer_t;
typedef __int32_t __clockid_t;
typedef __int32_t __daddr_t;
typedef __int64_t __swblk_t;

// mbstate_t for wide character support
typedef struct {
    int __count;
    union {
        uint32_t __wch;
        unsigned char __wchb[4];
    } __value;
} __mbstate_t;

// wint_t for wide characters
typedef __uint32_t __wint_t;

// wchar_t
#ifndef __cplusplus
typedef __uint32_t __wchar_t;
#endif

// File descriptor set
#define __NFDBITS (sizeof(__int32_t) * 8)
#define __FD_SETSIZE 1024
#define __FDELT(d) ((d) / __NFDBITS)
#define __FDMASK(d) ((__int32_t)1 << ((d) % __NFDBITS))

typedef struct {
    __int32_t __fds_bits[__FD_SETSIZE / __NFDBITS];
} __fd_set;

typedef __fd_set fd_set;

#endif // SYS__TYPES_H