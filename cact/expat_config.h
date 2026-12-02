/*
 * expat_config.h for CactOS — the build-time header upstream's configure/CMake
 * would generate (Expat has no Meson build of its own).  Hand-written: it only
 * records what CactLibc provides, and every value below is a checked fact about
 * the CactOS target, not a probe result.
 *
 *   BYTEORDER        x86_64 is little-endian (1234 = LIL_ENDIAN)
 *   HAVE_*_H         CactLibc ships fcntl.h, inttypes.h, stdint.h, stdlib.h,
 *                    string.h, strings.h, sys/stat.h, sys/types.h, unistd.h
 *   XML_DEV_URANDOM  entropy comes from /dev/urandom (random_dev_urandom.c),
 *                    which CactLibc's getrandom() also uses; no <sys/random.h>
 *   XML_DTD          parameter-entity / DTD parsing stays on (fontconfig reads
 *                    DTD-bearing configuration files)
 *   XML_GE           general entities enabled (the Expat default)
 *   XML_CONTEXT_BYTES  upstream's default context retention
 */
#ifndef EXPAT_CONFIG_H
#define EXPAT_CONFIG_H 1

#define BYTEORDER 1234

#define HAVE_FCNTL_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRINGS_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1

#define PACKAGE "expat"
#define PACKAGE_BUGREPORT "https://github.com/libexpat/libexpat/issues"
#define PACKAGE_NAME "expat"
#define PACKAGE_STRING "expat 2.10.0"
#define PACKAGE_TARNAME "expat"
#define PACKAGE_VERSION "2.10.0"

#ifndef STDC_HEADERS
#define STDC_HEADERS 1
#endif

#define XML_CONTEXT_BYTES 1024
#define XML_DEV_URANDOM 1
#define XML_DTD 1
#define XML_GE 1

#endif /* ndef EXPAT_CONFIG_H */
