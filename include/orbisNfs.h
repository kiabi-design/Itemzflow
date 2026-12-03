/*
 * Minimal orbisNfs.h stub for OpenOrbis toolchain
 * Provides NFS client functionality
 */

#ifndef ORBIS_NFS_H
#define ORBIS_NFS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// NFS mount options
typedef struct {
    const char* server_ip;
    const char* export_path;
    const char* mount_point;
    int read_only;
    int timeout_ms;
} OrbisNfsMountOptions;

// NFS functions
int sceNfsInit(void);
void sceNfsFinish(void);
int sceNfsMount(const OrbisNfsMountOptions* options);
int sceNfsUnmount(const char* mount_point);
int sceNfsIsMounted(const char* mount_point);

// File operations (using standard POSIX-like interface)
int sceNfsOpen(const char* path, int flags, int mode);
int sceNfsClose(int fd);
int sceNfsRead(int fd, void* buf, size_t count);
int sceNfsWrite(int fd, const void* buf, size_t count);
int sceNfsLseek(int fd, int64_t offset, int whence);
int sceNfsStat(const char* path, struct stat* buf);
int sceNfsMkdir(const char* path, int mode);
int sceNfsRmdir(const char* path);
int sceNfsUnlink(const char* path);
int sceNfsRename(const char* old_path, const char* new_path);
int sceNfsOpendir(const char* path, void** dirp);
int sceNfsReaddir(void* dirp, struct dirent* entry);
int sceNfsClosedir(void* dirp);

#ifdef __cplusplus
}
#endif

#endif // ORBIS_NFS_H