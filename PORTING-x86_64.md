# План работ: CactExpat x86_64 (порт Expat — ступень к sway)

Форк upstream **libexpat (Expat 2.10.0)** (`libexpat`). Нужен **fontconfig**:
разбор XML-конфигурации шрифтов (`fonts.conf`, `conf.d/*.conf`). Четвёртый
кирпич «слабы текста/шрифтов» и первый из пары «нет Meson вообще».

Как и `CactZlib` (у zlib тоже нет апстримного Meson), порт несёт **рукописный
`meson.build`** и линкует `ld -shared` с фиксированной базой — отдельного
`configure.sh`/`cact-ld` тут нет.

Состояние: **собирается, стейджится и упаковывается**
(`libexpat.so`, `expat.h`/`expat_external.h`, `repo/expat-2.10.0.cpkg`).

## Решения

1. **Версия — `R_2_10_0`** (последний релиз; рабочее дерево пользователя стояло
   на master в 172 коммитах после него — порт закреплён на теге).
2. **Рукописный Meson** (апстримного нет): компилируются `xmlparse.c`,
   `xmlrole.c`, `xmltok.c`, `xcs.c` (список `libexpat_la_SOURCES`) плюс
   `random_dev_urandom.c`. `xmltok_impl.c`/`xmltok_ns.c` — `#include`-unit'ы
   внутри `xmltok.c`, отдельно не собираются.
3. **База `0x73800000`**, soname `libexpat.so`; линковка `ld -shared -T
   libexpat.ld` (как `libz.so`/`clibc.so`), без NEEDED — неопределённые
   символы CactLibc разрешает ld.so из глобального `clibc.so`.
4. **`cact/expat_config.h` написан руками** — апстрим генерирует его через
   configure/CMake; здесь это фиксированный набор фактов о CactOS:
   `BYTEORDER=1234`, набор `HAVE_*_H`, `XML_DEV_URANDOM` (энтропия из
   `/dev/urandom`, тот же путь, что у `getrandom()` в CactLibc), `XML_DTD`,
   `XML_GE`, `XML_CONTEXT_BYTES=1024`.

## Что сделано

- **Сборка:** `build-meson/libexpat.so` — ELF64/DYN, `SONAME=libexpat.so`,
  первый `LOAD` по `0x73800000`; `NEEDED` пуст (символы из глобального clibc).
- **Стейдж:** `LocalRepoCactOS-x86_64/lib/libexpat.so` и
  `include/{expat.h,expat_external.h}`.
- **Пакет:** `repo/expat-2.10.0.cpkg` (3 файла).

## Проверки

```
cd CactExpat-x86_64
meson setup build-meson --cross-file cross/x86_64-cact-clang.ini
ninja -C build-meson            # libexpat.so
ninja -C build-meson stage      # .so + заголовки
ninja -C build-meson pkg        # repo/expat-2.10.0.cpkg
readelf -h/-l/-d build-meson/libexpat.so   # ELF64/DYN, база 0x73800000
```

## Открытые вопросы

- **Реестр баз** в `CactLibc ldso/ldso.h` не обновлён (там незакоммиченный WIP
  пользователя) — строку-заявку `0x73800000 libexpat.so` вписать, когда WIP
  уедет.
- **`expat.pc` не стейджится:** fontconfig берёт `.pc`-шим из своего
  `build-support/pc/`.
- **Только `random_dev_urandom.c`** собран: остальные источники энтропии
  (`getrandom`/`arc4random`/`getentropy`) требуют заголовков, которых у
  CactLibc нет; `/dev/urandom` есть.
