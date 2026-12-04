/*
 * Minimal sys/sysctl.h stub for OpenOrbis toolchain
 * Provides sysctl functionality for PS4
 */

#ifndef SYS_SYSCTL_H
#define SYS_SYSCTL_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// sysctl function
int sysctlbyname(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen);
int sysctl(int *name, int namelen, void *oldp, size_t *oldlenp, void *newp, size_t newlen);

// sysctl name components
#define CTL_UNSPEC       0
#define CTL_KERN         1
#define CTL_VM           2
#define CTL_VFS          3
#define CTL_NET          4
#define CTL_DEBUG        5
#define CTL_HW           6
#define CTL_MACHDEP      7
#define CTL_USER         8
#define CTL_MAXID        9

// CTL_KERN names
#define KERN_OSTYPE              1
#define KERN_OSRELEASE           2
#define KERN_OSREV               3
#define KERN_VERSION             4
#define KERN_MAXVNODES           5
#define KERN_MAXPROC             6
#define KERN_MAXFILES            7
#define KERN_ARGMAX              8
#define KERN_SECURELVL           9
#define KERN_HOSTNAME           10
#define KERN_HOSTID             11
#define KERN_CLOCKRATE          12
#define KERN_VNODE              13
#define KERN_PROC               14
#define KERN_FILE               15
#define KERN_PROF               16
#define KERN_POSIX1             17
#define KERN_NGROUPS            18
#define KERN_JOB_CONTROL        19
#define KERN_SAVED_IDS          20
#define KERN_BOOTTIME           21
#define KERN_NISDOMAINNAME      22
#define KERN_UPDATEINTERVAL     23
#define KERN_OSRELDATE          24
#define KERN_NTP_PLL            25
#define KERN_BOOTFILE           26
#define KERN_MAXFILESPERPROC    27
#define KERN_MAXPROCPERUID      28
#define KERN_DUMPDEV            29
#define KERN_IPC                30
#define KERN_DUMMY              31
#define KERN_PS_STRINGS         32
#define KERN_USRSTACK           33
#define KERN_LOGSIGEXIT         34
#define KERN_IOV_MAX            35
#define KERN_HOSTUUID           36
#define KERN_ARND               37

// CTL_HW names
#define HW_MACHINE               1
#define HW_MODEL                 2
#define HW_NCPU                  3
#define HW_BYTEORDER             4
#define HW_PHYSMEM               5
#define HW_USERMEM               6
#define HW_PAGESIZE              7
#define HW_DISKNAMES             8
#define HW_DISKSTATS             9
#define HW_SENSORS              10

// CTL_MACHDEP names (machine dependent)
#define MACHDEP_LOWER_LIMIT_UPD_VERSION  1

#ifdef __cplusplus
}
#endif

#endif // SYS_SYSCTL_H