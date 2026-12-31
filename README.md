# Extending the xv6 kernel on RISC-V

*Team project · Operating systems · C*

Our team worked on two parts of xv6 that translate an application's request into a memory or disk access.

## Larger files

The file system uses 1,024-byte blocks and 4-byte block addresses. An indirect block can therefore hold 256 addresses. Adding a second level of indirection lets one inode reach many more data blocks.

| Addressing method | Data blocks | Logical block numbers |
|---|---:|---:|
| Direct | 11 | 0–10 |
| Singly indirect | 256 | 11–266 |
| Doubly indirect | 65,536 | 267–65,802 |

The resulting addressing limit is **65,803 data blocks per file**. Actual storage also depends on available disk space.

For example, logical block 523 is 256 blocks into the doubly indirect region. Dividing that offset by 256 selects entry 1 of the outer block. The remainder selects entry 0 of the inner block. Both indices start at zero.

The allocation and cleanup paths have to agree. When truncating a file, the kernel frees each subtree before releasing its parent block.

## Reading a process ID

The kernel allocates a page for each process, writes the process ID into it, and maps it into user space with read permission. A program can then read its ID without making a system call.

A useful check compares the value read from the page with the result of the standard system call before and after a fork. The child should see its own ID even though it inherits much of the parent's address space.

## Team source code

- [File system branch](https://github.com/Marcnabil10/xv6-os/tree/fs)
- [Page table branch](https://github.com/Marcnabil10/xv6-os/tree/pgtbl)
