# xv6 · Page tables and file system tests

**Sophie Joseph Awad** · Operating Systems · Alexandria University  
C · RISC-V · xv6

I implemented recursive page table printing and wrote two user programs to exercise the kernel. This repository preserves my four contributions to our team project. The source snapshots and patches correspond to my original commits, before the team removed the supplemental tests for submission.

## Page table inspection

In [vm.c](pgtbl/kernel/vm.c), `vmprintwalk` visits valid entries across three levels. It builds the virtual address from each index and prints the entry and its physical address. It descends only when the entry points to another table, so it never interprets a mapped data page as a table.

The [smoke test](pgtbl/user/pgtblcheck.c) calls `kpgtbl()` between two log messages. It lets a reviewer inspect the printed hierarchy. It does not automatically validate the addresses.

## File system boundaries

[fsbound.c](fs/user/fsbound.c) writes a predictable byte pattern, reads it back, checks the end of the file, and removes the file before the next case.

| File size in blocks | What the test exercises in the extended file system |
| --- | --- |
| 11, 12, 13 | Transition from direct to singly indirect addressing |
| 267, 268, 269 | First doubly indirect data blocks |
| 524, 525 | Second group of doubly indirect data blocks |
| 525 → 269 | Truncation and verification that no old tail remains |

## Original contributions

- [Implement page table printing](https://github.com/Marcnabil10/xv6-os/commit/d8bb6c70387105e55acd6d5800d207ebde255076)
- [Add independent page table smoke test](https://github.com/Marcnabil10/xv6-os/commit/e7c8d0a25670200e47dde28680f17cd13d9b5921)
- [Add filesystem boundary and truncation tests](https://github.com/Marcnabil10/xv6-os/commit/25a886846b81b9404d561aa0379fa8fde6ac3e5e)
- [Register supplemental filesystem test](https://github.com/Marcnabil10/xv6-os/commit/f4738849c35bccab504bbfad26b718e144df31cd)

## Reproducing the changes

Apply each patch in a separate clean checkout of the matching team starter revision. The paths below assume this repository is the current directory.

```sh
root="$PWD"
git clone https://github.com/Marcnabil10/xv6-os.git team-xv6
git -C team-xv6 worktree add --detach ../page-lab 4b8c30f3249cd1fccb53515ecb91f832c527b5d5
git -C team-xv6 worktree add --detach ../file-lab 5d2547ddd43e1e7ef5924b93d06b69c396224ecc
git -C page-lab apply "$root/pgtbl/changes.patch"
git -C file-lab apply "$root/fs/changes.patch"
```

The patches reproduce my changes only. The file test needs the team's extended file system for the larger cases. To exercise it on the [completed file system](https://github.com/Marcnabil10/xv6-os/tree/c89d6d1d3ab78c7d836f510252e7f1187340d856), copy `fsbound.c` into `user/` and add `UPROGS += $U/_fsbound` before the `fs.img` rule in that checkout's Makefile. Run `make qemu` with the RISC-V toolchain installed, then run `fsbound` in the xv6 shell.

The [completed page table branch](https://github.com/Marcnabil10/xv6-os/tree/b92636d51bab881c51b4debd34b4afba6132b383) also contains the team's shared process ID work. The original xv6 [license](LICENSE) accompanies the source.
