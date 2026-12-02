# Vendored Expat — provenance and the CactOS additions

This repository is the CactOS port of **Expat** (the stream-oriented XML parser,
`libexpat`): upstream's sources are carried in place and the CactOS-specific work
is a stack of commits on the `cact` branch.

Expat is a lever of the **sway** port: fontconfig parses its XML configuration
(`fonts.conf`, `conf.d/*.conf`) with it.  Unlike the pixman/Mesa/wlroots/glib
ports, Expat **ships no Meson build** (only CMake and autotools), so — exactly
as CactZlib does — the port carries a small **hand-written `meson.build`** and
links the shared object with `ld -shared` against a fixed-base linker script.

| | |
|---|---|
| Upstream | <https://github.com/libexpat/libexpat> |
| Ref | tag `R_2_10_0` — commit `a70841d9` |
| Vendored from | full clone (the workspace tree predates the port) |
| Branch | `cact` (the vendored tree + the Cact commits) |
| Sync tool | `./sync.sh` (cactsync, rebase onto a newer `R_2_10_*` tag) |

## Files CactOS adds

| Path | Role |
|---|---|
| `meson.build` | The hand-written build (upstream has none): compiles the library and links `libexpat.so` |
| `meson_options.txt` | The `cactlib`/`lr_lib`/`cpkg_py` path options (as CactZlib) |
| `cross/x86_64-cact-clang.ini` | Cross file (system `none`, `-m64`; the port flags live in `meson.build`) |
| `libexpat.ld` | Linker script: fixed base `0x73800000`, unversioned soname |
| `cact/expat_config.h` | The build-time header upstream's configure/CMake would generate, written by hand |
| `pkg/expat/manifest` | The `.cpkg` package manifest |

`build-meson/`, `repo/` and `pkg/*/payload/` are build output and ignored.

## Edited upstream files

| File | Change |
|---|---|
| `.gitignore` | A CactOS section is appended |

No upstream source file is edited.

## Deliberate deviations from upstream

1. **Build system is hand-written.**  Upstream has no Meson build; the port
   carries a minimal one (the CactZlib precedent) rather than vendoring CMake or
   autotools into the cross build.
2. **`expat_config.h` is committed, not generated.**  It records checked facts
   about CactOS (byte order, available headers, `/dev/urandom` entropy, DTD/GE
   on, context bytes).
3. **Entropy from `/dev/urandom`** (`XML_DEV_URANDOM`, `random_dev_urandom.c`):
   CactLibc's `getrandom()` wraps the same device, but `random_getrandom.c` wants
   `<sys/random.h>`, which CactLibc does not ship.
4. **Fixed base `0x73800000`**, unversioned soname `libexpat.so` (cactfs carries
   no symlinks).
5. **No DT_NEEDED on clibc** — like `libz.so`, the undefined CactLibc symbols are
   resolved by ld.so from the global `clibc.so` at load time.
