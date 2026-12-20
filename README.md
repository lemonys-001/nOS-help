# nOS Native

A native, browser-free nOS based on the original 32-bit freestanding kernel from [lemonys-001/nOS](https://github.com/lemonys-001/nOS). The desktop is drawn directly into the VESA framebuffer by C kernel code; keyboard, mouse, timer, memory management, filesystem access, and app interaction are handled by the kernel. It now includes a geometric nOS boot splash and movable app windows with minimize, maximize/restore, close, and taskbar restore controls. **There is no browser, HTML, JavaScript runtime, web server, or web-based shell in this project.**

This repository intentionally starts from the upstream kernel's stable single-window design rather than copying its browser-based edition. It retains the Windows 7-inspired desktop and its built-in native apps: Notepad, Snake, Settings, and the nScript console. The original kernel sources and their design notes live in [`legacy/`](legacy/README.md).

## Build and run

On Debian or Ubuntu, install the cross-build and emulator tools:

```sh
sudo apt-get update
sudo apt-get install build-essential gcc-multilib nasm xorriso grub-pc-bin qemu-system-x86 python3
```

Then build and boot the native OS in QEMU:

```sh
make -C legacy
make -C legacy run
```

Log in with `nos`. For serial diagnostics, use `make -C legacy run-serial`. For interactive VNC access on your machine, run `make -C legacy run-vnc` and connect a VNC client to `localhost:5900`. Build output (kernel, initrd, ISO, and intermediate objects) is generated under `legacy/` and is not source code.

## CI workflows

- **Build native nOS and publish release**: create a `vX.Y.Z` tag or run the workflow manually and provide a release tag. It builds the ISO and kernel, then attaches both to a GitHub Release.
- **QEMU VNC boot test**: run manually from GitHub Actions. It builds the ISO, boots QEMU with its VNC display enabled, checks the serial log reached the scheduler, and uploads the ISO and boot log as artifacts. GitHub-hosted runners are isolated and temporary, so that CI VNC port is not exposed for an interactive remote connection; use `make -C legacy run-vnc` for a live local VNC session.

## What “native” means here

- The bootable system is a freestanding 32-bit x86 kernel (Multiboot), not a Linux live image hosting a browser UI.
- The desktop and applications are kernel-side C drawing and input code. There are no web documents or embedded webviews.
- The kernel includes basic interrupt/input handling, a framebuffer graphics layer, a bitmap physical allocator and heap, a read-only initrd VFS, a PIT scheduler, and an experimental ring-3 syscall/demo path.
- It is an early hobby OS, not a general-purpose replacement for Linux yet. Hardware support is limited; there is no network stack, sound, USB, SMP, mature disk/filesystem driver, or broad third-party native application ecosystem. The bundled filesystem is an initrd, and changes are currently not persistent across reboot.

## Native-first roadmap

1. Keep the bootable native desktop and all apps independent of browser technologies.
2. Harden the kernel and test interactive behavior in QEMU before expanding the window manager.
3. Add persistent storage and a writable native filesystem before promising saved user documents.
4. Grow native drivers and user-mode APIs incrementally; any future app should use nOS interfaces, not a web runtime.

Window controls: drag a title bar to move the app window; use `-` to minimize, `O` to maximize/restore, and `X` to close. The taskbar's app button restores a minimized window. The current desktop still displays one app window at a time; independent overlapping app windows are not implemented yet. See [`legacy/README.md`](legacy/README.md) for kernel details and build instructions. The upstream repository also contains a separate browser-based product; that edition is deliberately not included here.
