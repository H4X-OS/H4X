# H4X

H4X is a small educational operating system for the RISC-V architecture. It
is designed to make the path from machine startup to an interactive user
program easy to read, build, and extend.

The project contains a compact kernel, a user-space library, a command shell,
an in-memory file system, process management, timers, traps, and a complete
system-call path. The implementation favors clear control flow and useful
extension points over production-level hardware support.

## What H4X demonstrates

- Direct boot on the QEMU `virt` machine
- RISC-V supervisor-mode startup and user-mode programs
- Trap entry, trap return, and system-call dispatch
- Process records with parent and child relationships
- `fork`, `wait`, `exit`, `kill`, `exec`, and process inspection
- Timer ticks, sleeping processes, and scheduler hooks
- Kernel allocation and a deliberately simple virtual-memory layer
- In-memory files, directories, inodes, file descriptors, and pipes
- An interactive shell with built-in commands
- Nested shells created through the H4X process interface
- Automatic native or container-based builds

H4X is intentionally small. Several low-level parts are teaching baselines
rather than complete replacements for a mature operating system. Those
boundaries are kept visible in the source so they can become practical
assignments or experiments.

## Repository layout

```text
kernel/     Kernel C and assembly files
user/       User programs, shell, user library, and startup code
include/    Headers shared by kernel tools and user programs
tools/      File-system image builder
scripts/    Smoke tests and helper scripts
Makefile    Native and container build rules
Dockerfile  Reproducible build environment
README.md   Project guide
```

The repository intentionally contains source files and build support only.
Generated kernels, file-system images, PDF handbooks, rendered images, and
local test output are ignored by Git.

## Requirements

The preferred host setup provides:

- Git
- GNU Make
- Python 3
- QEMU with `qemu-system-riscv64`
- A RISC-V cross compiler, linker, and `objcopy`

The Makefile can use Podman or Docker when the native RISC-V tools are not
installed. A container engine is therefore a convenient alternative to
installing the complete cross-compilation toolchain on the host.

## Fresh Ubuntu setup

The following commands install the native prerequisites on a new Ubuntu
installation:

```bash
sudo apt update
sudo apt install -y \
  git \
  build-essential \
  make \
  python3 \
  ca-certificates \
  qemu-system-misc \
  gcc-riscv64-unknown-elf \
  binutils-riscv64-unknown-elf
```

The RISC-V packages are provided by the `universe` repository. If the package
manager cannot find them, enable that repository and repeat the installation:

```bash
sudo apt install -y software-properties-common
sudo add-apt-repository universe
sudo apt update
sudo apt install -y gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf
```

Verify the important commands:

```bash
git --version
make --version
python3 --version
riscv64-unknown-elf-gcc --version
riscv64-unknown-elf-ld --version
riscv64-unknown-elf-objcopy --version
qemu-system-riscv64 --version
```

Clone and run the project:

```bash
git clone https://github.com/H4X-OS/H4X.git
cd H4X
make
make qemu
```

### Container-only setup

If you do not want to install the RISC-V toolchain, QEMU, Make, or Python on
the host, use Docker directly. Only Git and Docker are required on the host:

```bash
sudo apt update
sudo apt install -y git ca-certificates docker.io
sudo systemctl enable --now docker
sudo usermod -aG docker "$USER"
newgrp docker
docker run --rm hello-world
```

Clone H4X and run the complete build inside the image:

```bash
git clone https://github.com/H4X-OS/H4X.git
cd H4X
docker build -t h4x:local .
docker run --rm -it \
  -v "$PWD:/opt/h4x" \
  -w /opt/h4x \
  h4x:local make qemu
```

The image installs the cross compiler, binutils, QEMU, Make, and Python from
its `Dockerfile`. The project directory is mounted into the container, so the
generated `build/` directory is visible on the host. The `-it` flags are
required for the interactive H4X shell.

After the one-time Docker setup, you can also install `make` and `python3` on
the host and use the automatic project entry point:

```bash
sudo apt install -y make python3
make
make qemu
```

In that mode, the Makefile detects the missing native RISC-V tools, builds the
image from `Dockerfile`, and invokes the build or QEMU through Docker. Podman
can be used with the same commands by replacing `docker` with `podman`; its
SELinux-enabled volume syntax may require adding `:Z` to the mount.

### How the Makefile chooses the backend

The selection is automatic:

| Available on the host | `make` uses | `make qemu` uses |
|---|---|---|
| RISC-V compiler, linker, `objcopy`, Python, and QEMU | Native host tools | Native QEMU |
| A container engine but no complete native toolchain | Container build | QEMU inside the container |
| Neither complete native tools nor a container engine | Error with setup guidance | Error with setup guidance |

You can see which path is being used from the first line printed by Make. A
native build prints compiler commands directly. A container build prints
`Native RISC-V build tools not found; using ...` and then shows the
`docker build` or `podman build` command.

## Build

From the project directory:

```bash
make
```

The build creates files below `build/`, including the kernel ELF image, a
flat kernel binary, object files, and the generated file-system image.

To remove generated output:

```bash
make clean
```

## Run H4X

Start QEMU with the interactive shell:

```bash
make qemu
```

QEMU runs without a graphical window and connects its serial console to the
current terminal. Type commands at the `H4X` prompt. The root shell can be
closed with `exit`; H4X then performs a clean QEMU shutdown instead of leaving
the terminal attached to a halted guest.

When a native toolchain or QEMU is unavailable, `make qemu` automatically
builds and runs the project through the available container engine. The
project directory is mounted into the container, so generated `build/`
artifacts remain in the checkout.

## Shell commands

The shell accepts one command line at a time and supports the following
commands:

```text
help
ls
mkdir NAME
cd PATH
cd ..
pwd
echo TEXT
cat PATH
welcome
hello [NAME]
rm PATH
ps
sleep TICKS
uptime
history
shell
fork-demo
exit
```

`welcome` is a text file stored at `/welcome`, not an executable program. Use
`cat /welcome` from any directory. The `hello` command is a user-space C
program linked into the image; it prints a greeting and optionally a name.

`sleep` pauses the current process for the requested number of timer ticks.
The `shell` command creates a nested shell process. Each nested shell has its
own process identifier and prompt level. `history` displays the active shell
levels and their process identifiers. `exit` leaves the current nested shell
and returns to its parent; leaving the root shell shuts down the guest.

## Tests

Run the source and assignment checks:

```bash
make test
```

Run the automated QEMU interaction test:

```bash
make qemu-smoke
```

The smoke test boots the kernel, exercises file commands, timers, process
inspection, nested shells, history, and clean shutdown.

## Design notes

`kernel/main.c` initializes the major kernel subsystems in a readable order.
`kernel/entry.S` and `kernel/start.c` perform the earliest machine setup.
`kernel/proc.c` owns process records, scheduling state, sleep and wakeup
operations, and parent-child bookkeeping. `kernel/vm.c` and `kernel/kalloc.c`
provide the current memory baseline. `kernel/fs.c`, `kernel/file.c`,
`kernel/bio.c`, and `kernel/log.c` form the file and transaction layers.
`kernel/uart.c` and `kernel/console.c` provide the serial console used by the
shell.

The current memory mapping is intentionally simple and is a clear extension
point for a full Sv39 page-table implementation. The disk hook is also kept
small and in-memory so that students can follow file operations before
working on persistent VirtIO storage.

## Source-first workflow

Keep generated output out of commits. A clean development cycle is:

```bash
make clean
make
make qemu-smoke
make test
```

The source tree is the authoritative H4X implementation. Build products are
reproducible and are created locally when needed.
