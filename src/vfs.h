#ifndef VFS_H
#define VFS_H

#include <Print.h>

typedef void (*VfsHandler)(Print& out, const char* path, const char* mode, const char* data);

struct VfsEntry {
    const char* prefix;
    VfsHandler handler;
};

void vfs_cat(Print& out, const char* path);
void vfs_write(Print& out, const char* path, const char* data);

#endif
