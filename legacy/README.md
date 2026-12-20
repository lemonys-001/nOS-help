# nOS

A 32-bit graphical operating system built from scratch, mimicking the aesthetic of Windows 7.

## Status note

A multi-window rewrite previously caused a startup hang, so the desktop retains one app window at a time. The native splash and current title-bar interactions (drag, minimize, maximize/restore, close, and taskbar restore) are implemented incrementally. CI's QEMU boot smoke test should still be followed by interactive testing.

## Roadmap

- Phase 1: Foundation (Boot & Graphics) ✅
- Phase 2: Interrupts & Input (GDT, IDT, PS/2 keyboard/mouse) ✅
- Phase 3: Memory Management (PMM, heap) ✅
- Phase 4: GUI Engine (compositor, taskbar, cursor) ✅
- Phase 5: Filesystem (initrd VFS) ✅
- Phase 6a: Preemptive kernel task scheduler (PIT, context switching) ✅
- Phase 6b: Ring 3, TSS, syscalls, flat-binary user program ✅
- Phase 7: Userland Apps (login, notepad, snake, settings) ✅
- nScript console, added in isolation on the stable single-window desktop ✅
- Native framebuffer boot splash with nOS citrus mark
- Movable, single-app window with minimize/maximize/restore/close controls
- Planned: overlapping independent windows, persistent storage, broader drivers

## Window controls

- Drag the title bar to move the active app window.
- **-** minimizes to the taskbar; click the app taskbar button to restore.
- **O** maximizes/restores while remembering the prior position.
- **X** closes the active app window.

The desktop intentionally shows one app window at a time for now. Maximized app content retains its normal layout; multiple overlapping windows and resize behavior are not implemented.

## Apps

- **Login screen** — real text input, masked password field, `nos` + Enter to unlock.
- **Notepad** — real 1KB text buffer, live keystrokes.
- **Snake** — WASD grid movement, collisions, food, score, game-over/restart, PIT-paced.
- **Settings** — click a swatch to change the live desktop background color.
- **nScript Console** — a small original Lua-inspired interpreter (not real Lua — see `nscript.c` for why). Variables, `if/while`, `print()`, `setbg()`, `launch()`.

### Try it

```bash
make run
```
Log in with `nos`, open an app, drag its title bar, and try the minimize/maximize/close buttons. The splash appears during startup before the login screen.

## Earlier phases

- **Phase 1** — Multiboot boot into a 1024x768x32 VESA framebuffer.
- **Phase 2** — GDT, IDT, 8259 PIC remap, PS/2 keyboard + mouse drivers, COM1 serial debug output.
- **Phase 3** — Bitmap physical frame allocator (`pmm.c`) and a first-fit kernel heap (`heap.c`).
- **Phase 4** — Double-buffered drawing (`gfx.c`) and a 5x7 bitmap font (`font.c`).
- **Phase 5** — A custom initrd format (`tools/mkinitrd.py`), parsed read-only (`vfs.c`).
- **Phase 6a** — PIT-driven preemption (`pit.c`), an xv6-style context switch (`swtch.s`), round-robin scheduler (`task.c`).
- **Phase 6b** — TSS, `int 0x80` syscall gate, ring-3 privilege transition, a VFS-loaded flat-binary ring-3 demo program.

### Files

```
boot.s                    Multiboot bootloader
kernel.c                  Kernel entry, init sequence, task creation
gdt.c / gdt_flush.s        GDT + TSS setup
idt.c / idt_flush.s        IDT setup
isr.c / isr_stubs.s        Exception + IRQ + syscall gate handling
pic.c                      8259 PIC remap
keyboard.c                 PS/2 keyboard driver
mouse.c                    PS/2 mouse driver
serial.c                   COM1 debug output
pmm.c                      Physical memory manager (bitmap frame allocator)
heap.c                     Kernel heap (kmalloc/kfree)
gfx.c                      Double-buffered drawing primitives
font.c                     5x7 bitmap font (uppercase only)
splash.c                    Native framebuffer boot splash screen
compositor.c               Task-loop wrapper around the window manager
desktop.c                  Window manager (chrome, resize) + Login/Notepad/Snake/Settings/Console apps
nscript.c                  Small original Lua-inspired scripting interpreter
vfs.c                      initrd parser / file reader
pit.c                      PIT timer driver (IRQ0) + tick counter
task.c / swtch.s            Round-robin scheduler + context switch
syscall.c                  int 0x80 syscall dispatcher
usermode.s                 Ring0 -> ring3 privilege transition
user_load.c                Loads + runs a flat binary from the VFS in ring 3
hello_user.s                Tiny position-independent ring-3 demo program
tools/mkinitrd.py          Host-side initrd packer (run by the Makefile)
initrd/                    Files packed into initrd.img (hello.bin is generated, not committed)
include/                   Headers for all of the above
linker.ld                  Links the kernel at 1MB
Makefile                   Build system (nasm + gcc -m32 + ld + grub-mkrescue + mkinitrd.py)
```

### Build & Run

```bash
# Ubuntu/Debian dependencies
sudo apt-get install build-essential gcc-multilib nasm xorriso grub-pc-bin qemu-system-x86 python3

make
make run           # login screen -> desktop with resizable/minimizable/maximizable windows
make run-serial     # also streams PMM/heap/VFS/task/syscall debug logs
```

## CI

Every push to `main` triggers a GitHub Actions build that compiles the kernel, builds the initrd, boots it headlessly in QEMU as a smoke test, and uploads `nOS.bin`, `nOS.iso`, and the serial debug log as workflow artifacts. This only verifies the OS *boots* -- it cannot interact with the desktop, which is why GUI changes are kept small and isolated rather than bundled into large rewrites.

## License

TBD
