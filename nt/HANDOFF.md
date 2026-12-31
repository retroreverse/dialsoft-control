# DialSoft CONTROL 4.0 NT, 2001-05-13: HANDOFF (2026-12-23)

**Status: byte-identical.** `out/dialctrl.DLL` is TLINK32's own output, 118,784 bytes, `cmp -s` exit 0.
SHA-256, built and released: `63062c81e72982da2fafe6091156cc19d9c18b36b2fbfc0d52996ac149656a64`.

    python3 build.py            # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py          # whole file against a fresh extraction, then section by section
    python3 -I tools/funcdiff.py            # function by function, after a change; add a name for its listing

Reference: `DialSoft CONTROL 4.0 NT.zip` > outer `DATA.Z` > `dialctrl.DLL`, linked 2001-05-13 15:22:24. The 1999-10-03
build in the same zip (`NTCTRL.ZIP`) is `../dialsoft-control-40-nt`, where this source started; it was not changed.

## Files

- `src/CTRL.C`, `src/RADIUS.C`, `src/CTRL2.C`: the three units, 183 functions. `CTRL.H`, `DIALCTRL.H`.
- `src/ACTIVATE.C`: the activation check, included by `CTRL.C`. **Do not publish or print it.**
- `vendor/inc`, `vendor/lib`: Worldgroup 3 NT headers and import libraries, the same as for the 1999 build.

The DLL, `ref/`, `obj/` and `out/` are vendor files.

## Toolchain: the same as in 1999

Borland C++ 5.0 (BCC32, TLINK32 1.6.71) in the private Wine prefix `.wine/`; same options, link order and library
order. libfaketime holds 2001-05-13 15:22:24 (UTC). TimeDateStamp `7acc2aad` is Borland's: DOS date in the low word,
DOS time in the high word. Nothing is changed after the link.

## Differences from the 1999-10-03 build

| | 1999 | 2001 |
|---|---|---|
| File | 114,688 | 118,784 |
| `CODE` / `DATA` raw size | 84,480 / 14,336 | 87,552 / 14,848 |
| Relocations | 3,801 | 3,879 |
| Functions | 178 | 183 |

Other sections have the same raw size. The 12 exports keep their names and ordinals.

- **RADIUS caller list (new).** `new_hdlauth` keeps User-ID and caller ID of each logon (`add_callerid`),
  `new_hdllogoff` drops them (`remove_callerid`), and a new global command (default `/CALLERID`, key `SYSOP`) shows
  them (`list_callerids`). 1999 only formatted the two into a buffer.
- **`newhdl_seslim` returns no value.** In 1999 it returned 360.
- **Addresses exempt from the global IP limit (new).** Ten patterns in the configuration, `excluded_ip`, asked by
  `ctrl_hdlcon`; the miscellaneous screen has ten more fields.
- **Configuration record:** `global_max_ip` is an `int` instead of a `char`; `exclude_ip`, `callerid_cmd` and
  `callerid_key` are new. The record is 4,108 bytes instead of 4,100.
- **Four-digit years:** `long_date` for the expiry of a locked account (screen and configuration listing). Below 80 is 20xx.
- **New user notices** go out with `gmeSendMsg` after `valadr`, from `Sysop`, with number, date and time set; before,
  `simpsnd` from the new user. `newvfy` no longer requires the recipient to be a local User-ID.
- **`fix_hours`** keeps an `a` in the second position.
- **Activation:** the check knows five more products, and CONTROL has another product number.
- Start-up message `Control v4.0 for WG3.2` instead of `v3.2`. The module still calls itself `CONTROL 2.01`.

Faults of the vendor, kept:

- `remove_callerid` builds the shorter list but never puts it in place of the old one, so it leaks, and the last
  entry disappears instead of the right one. Both list functions also leave debug lines in `dial.log`.
- The caller list keeps 100 bytes for each name and does not check the length.
- `newhdl_seslim`: a caller that uses the result gets whatever is in EAX.

Beside the DLL, only `dialctrl.msg` (2000-05-10) is new. `DIALCTRL.MCV`, `DIALCTRL.MAP` and `dialctrl.h` are the 1999
files, so the map does not describe this DLL.

## Notes on the source

- Without a map, new names are ours: `long_date`, `excluded_ip`, `add_callerid`, `remove_callerid`,
  `list_callerids`, `callers`, `ncallers` and the new configuration fields. The other names are from the 1999 work.
- `new_hdlauth` starts with `(void)userid; (void)caller;`. The compiler loads both into registers only if something
  else uses them; what the vendor had there is unknown.
- The list is plain bytes with offsets, not an array of structures: the address arithmetic shows it.

The match proves code and data, not names of locals, comments or layout. The DLL was not run on a BBS. The archive was
only read, nothing outside this directory was changed, and nothing was committed.
