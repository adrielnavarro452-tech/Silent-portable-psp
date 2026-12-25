# PSP native bootstrap

This directory is a PSP SDK starter, **not yet the full 3D game**.

Requirements:
- PSPSDK toolchain (`psp-gcc`, `psp-config`, `make`)
- A PSP or PPSSPP for testing

Build from this directory:

```sh
make
```

The result should be `EBOOT.PBP` when built with a configured PSPSDK. This environment did not have PSPSDK installed, so no PBP has been compiled or hardware-tested.

Current native milestone: title / outbreak broadcast / placeholder first-night state.
Next: replace the debug-screen loop with the low-resolution raycaster and gameplay systems from the web demo.
