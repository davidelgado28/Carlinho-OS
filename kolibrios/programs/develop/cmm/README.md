# C-- (SPHINX C--) compiler

The C-- compiler used to build the KolibriOS programs under `programs/cmm`.

These sources used to live in the KolibriOS tree at `programs/develop/cmm`,
alongside a pair of prebuilt host binaries committed at `programs/cmm/c--`.
The binaries were last refreshed in 2022 and the sources moved on without
them, so the published Windows and Linux compilers no longer understood
`/OPATH` - an option every KolibriOS build rule passes. Building them here,
from the sources, removes that whole class of drift.

## Building

| Target | Command | Output |
| --- | --- | --- |
| Linux i386 | `make -f Makefile.lin32` | `c--` (static ELF) |
| Windows i386 | `make -f Makefile.win32` | `c--.exe` |

The Linux target needs a multilib gcc; the Windows target needs
`g++-mingw-w64-i686` - the C-only mingw package has no `cc1plus` and these
sources are C++.

`make -f Makefile.lin32 install` copies the result to `../../cmm/c--/c--.elf`,
which is where it lands when this repository is checked out as a submodule of
the KolibriOS tree at `programs/develop/cmm`.

## Why there is no 64-bit build

The compiler stores pointers in `int` fields and casts them back, for instance
in `toka.cpp`:

    (postbuf+posts)->num = (int)itok.rec;

and in `main.cpp`:

    idrec *ptr = (idrec *)(postbuf+i)->num;

On x86_64 that truncates the pointer. `-fpermissive` silences the error and
produces a compiler that miscompiles quietly, which is worse than not having
one. Making this 64-bit clean means widening those fields and auditing every
such cast - real work, and it needs tests to be worth trusting.

It is also not urgent: the Linux binary is statically linked i386 and runs on
x86_64 hosts. Multilib is needed to *build* it, not to *run* it, and the
building happens here.

## KolibriOS-native build

`Tupfile.lua` builds the compiler as a KolibriOS executable, but only from
inside the KolibriOS tree: it links against newlib and `libc.dll.a` from the
KolibriOS SDK, which that tree produces. It is therefore driven by the main
repository's build, not by the CI here, and ships on the ISO as
`/develop/c--/c--`.

## Configuration

`c--.ini` holds the compiler's default switches. Note that the KolibriOS tree
carries a second, different copy at `programs/cmm/c--/c--.ini`, and it is that
one the build installs next to the compiler. The two disagree about the target
CPU among other things, so they are not interchangeable; reconciling them is a
separate job.
