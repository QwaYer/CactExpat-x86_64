# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 CactOS Project

# ==============================================================================
# CactExpat-x86_64 — Expat for CactOS userspace
# ==============================================================================
#
# The upstream tree is carried verbatim (see UPSTREAM.md); this build is the
# Cact addition.  Upstream ships no Meson build (only CMake/autotools), and the
# port follows CactZlib: a small hand-written Meson build compiles Expat's four
# objects plus the /dev/urandom entropy source against CactLibc and links
#
#   build-meson/libexpat.so   shared, fixed base 0x73800000 (libexpat.ld)
#
#   meson setup build-meson --cross-file cross/x86_64-cact-clang.ini
#   ninja -C build-meson            # libexpat.so
#   ninja -C build-meson stage      # libexpat.so + headers into LocalRepo
#   ninja -C build-meson pkg        # repo/expat-<ver>.cpkg
# ==============================================================================

project('cact-expat', 'c',
  version: '2.10.0',
  meson_version: '>=1.0.0',
  default_options: [
    'c_std=c99',
    'warning_level=0',            # Expat is vendored; -w below, as for zlib
    'buildtype=plain',
  ])

fs = import('fs')
bash = find_program('bash')
ld = find_program('ld')
python3 = find_program('python3')

src_root = meson.project_source_root()

# Path options are relative to this repo's root unless absolute.
_cactlib = get_option('cactlib')
cactlib = _cactlib.startswith('/') ? _cactlib : src_root / _cactlib
_lr_lib = get_option('lr_lib')
lr_lib = _lr_lib.startswith('/') ? _lr_lib : src_root / _lr_lib
_cpkg_py = get_option('cpkg_py')
cpkg_py = _cpkg_py.startswith('/') ? _cpkg_py : src_root / _cpkg_py

cactlib_inc = cactlib / 'include'
if not fs.is_dir(cactlib_inc)
  error('CactLibc headers not found at ' + cactlib_inc +
        '  —  checkout the sibling repo or pass -Dcactlib=<path>')
endif

# Expat is vendored, so its warnings stay out of the CactOS build log (-w, as
# for zlib).  -D__CACT__ marks a CactLibc target.  The one build-time header
# upstream's configure/CMake would generate — expat_config.h — is supplied by
# the port under cact/ (it only records what CactLibc provides).
expat_c_args = [
  '-ffreestanding', '-fno-stack-protector', '-nostdlib', '-nostdlibinc',
  '-D__CACT__', '-w',
  '-isystem', cactlib_inc,
]

# Upstream's libexpat_la_SOURCES plus the /dev/urandom entropy source
# (expat_config.h sets XML_DEV_URANDOM, so xmlparse.c calls
# writeRandomBytes_dev_urandom).  xmltok_impl.c / xmltok_ns.c are #included by
# xmltok.c, never compiled directly.
libexpat_a = static_library('expat',
  files(
    'expat/lib/xmlparse.c',
    'expat/lib/xmlrole.c',
    'expat/lib/xmltok.c',
    'expat/lib/xcs.c',
    'expat/lib/random_dev_urandom.c',
  ),
  c_args: expat_c_args,
  include_directories: [include_directories('expat/lib'), include_directories('cact')],
  pic: true)

# The same link shape as clibc.so/libz.so: ld -shared against a script that pins
# the base, with no libc dependency of its own — the undefined CactLibc symbols
# are resolved by ld.so from the global clibc.so at load time.
libexpat_so = custom_target('libexpat-so',
  input: libexpat_a,
  output: 'libexpat.so',
  command: [ld, '-m', 'elf_x86_64', '-shared', '-nostdlib',
            '--hash-style=both', '-soname=libexpat.so',
            '-T', src_root / 'libexpat.ld', '-o', '@OUTPUT@',
            '--whole-archive', libexpat_a, '--no-whole-archive'],
  depend_files: files('libexpat.ld'),
  build_by_default: true)

# ------------------------------------------------------------------------------
# Stage into the image tree and build the package
# ------------------------------------------------------------------------------

include_dir = lr_lib / 'include'

run_target('stage',
  command: [bash, '-c',
            'set -e; mkdir -p "' + lr_lib + '" "' + include_dir + '"; ' +
            'cp -f "$1" "' + lr_lib + '/libexpat.so"; ' +
            'cp -f "$2" "' + include_dir + '/expat.h"; ' +
            'cp -f "$3" "' + include_dir + '/expat_external.h"',
            'bash', libexpat_so, files('expat/lib/expat.h'),
            files('expat/lib/expat_external.h')])

pkg_src = src_root / 'pkg' / 'expat'
pkg_repo = src_root / 'repo'

run_target('pkg',
  command: [bash, '-c',
            'set -e; ' +
            'rm -f "$2"/*.cpkg; rm -rf "$1/payload"; mkdir -p "$1/payload/lib" "$1/payload/include" "$2"; ' +
            'cp -f "$3" "$1/payload/lib/libexpat.so"; ' +
            'cp -f "$4" "$1/payload/include/expat.h"; ' +
            'cp -f "$5" "$1/payload/include/expat_external.h"; ' +
            python3.full_path() + ' "$6" build "$1" --repo "$2"; ' +
            python3.full_path() + ' "$6" index "$2"',
            'bash', pkg_src, pkg_repo, libexpat_so, files('expat/lib/expat.h'),
            files('expat/lib/expat_external.h'), cpkg_py])
