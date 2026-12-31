# DialSoft CONTROL 4.0 NT, 1999-10-03: HANDOFF (2026-12-23)

**Status: byte-identical.** `out/dialctrl.DLL` is TLINK32's own output, 114,688 bytes, `cmp -s` exit 0.
SHA-256, built and released: `5074404b6f56ee43b5fcd060533724407cc10f9d204b39e74ffaf47030da38ec`.

    python3 build.py            # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py          # whole file against a fresh extraction, then section by section
    python3 -I tools/funcdiff.py            # function by function, after a change; add a name for its listing

## Reference: the archive holds two different DLLs

| Where in `DialSoft CONTROL 4.0 NT.zip` | Size | SHA-256 | Linked | Here |
|---|---|---|---|---|
| `NTCTRL.ZIP` > `DATA.Z` > `DIALCTRL.DLL` | 114,688 | `5074404b6f56ee43...` | 1999-10-03 21:02:54 | **rebuilt** |
| `DATA.Z` (2001-05-13) > `dialctrl.DLL` | 118,784 | `63062c81e72982da...` | 2001-05-13 15:22:24 | not done |

The 1999 build is the one the task dates. The 2001 build is newer and larger, and has no reconstruction yet.
The archive says 4.0; both DLLs call themselves `CONTROL 2.01`, and the start-up message says `Control v3.2 for WG3.2`.

`DATA.Z` is an InstallShield 3 archive; `tools/installz.py` reads it. The one in `NTCTRL.ZIP` also holds the
vendor's link map, `DIALCTRL.MAP`, which gave the file names, the public names and the order of the data.

## Files

- `src/CTRL.C`, `src/RADIUS.C`, `src/CTRL2.C`: the vendor's three units, 178 functions. `CTRL.H`, `DIALCTRL.H`.
- `src/ACTIVATE.C`: the activation check, included by `CTRL.C`. **Do not publish or print it.** The vendor's check
  covers its other products too. `tools/funcdiff.py` says only whether the bytes match.
- `vendor/inc`: Worldgroup 3 NT headers (1997), from `research/elwynor-rebuilds/ezeafk/.../SDK3`.
- `vendor/lib`: import libraries. `wgserver.lib` from `../the-doctor-nt`; `galgsbl.lib` and `galme.lib` name their DLL
  in small letters, as the original does (`galme.lib` from `../hwm-text-editor`).

The DLL, `ref/`, `obj/` and `out/` are vendor files.

## Toolchain

Borland C++ 5.0 under Wine; `build.py` checks the hashes.

- `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k-`: no optimisation options, unlike 2.0 NT.
- `TLINK32 -Tpd -ap -c -m -V3.10` (1.6.71), no `.DEF` file: `C0D32 CTRL RADIUS CTRL2`, then
  `galme galgsbl CW32MTI IMPORT32 wgserver`.
- libfaketime holds 1999-10-03 21:02:54 (UTC) for the compiler and linker. TimeDateStamp `a85b2743` is Borland's: DOS
  date in the low word, DOS time in the high word. Nothing is changed after the link.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix.

## What decided the last bytes

- **Compiler.** `BC50`, not the `BC5` copy of August 1996: that one widens masked bytes and words differently.
- **Headers.** `swtcls` takes a `GBOOL`, but `haskey` returns `INT`. Header sets with "LLM-RESTORED" lines do not fit.
- **Library order.** TLINK32 sorts the imports with an unstable heap sort. Its inverse gave the order
  (`blademaster-nt-decomp/build/whole-dll/IDATALAB`).
- **Output name.** The export table holds the name on the link line, `dialctrl.DLL`.
- **Export ordinals** follow the prototypes in `CTRL.H`.
- `new_hdlauth` ends with `(void)userid; (void)caller;`. The compiler keeps both in registers only if something uses
  them after the call; what the vendor had there is unknown.

## Differences from 2.0 NT (1997-10-16, `CONTROL 1.7`)

- **RADIUS.C is new.** It loads `tcpradus.dll` and takes over its session limit (always 360), authentication (always
  accepts) and logoff hooks. The old handlers are saved.
- **Client/server users:** `CSUserConnect`, through `hook_connect`, applies the IP control and the special access.
- **Limit of users from one address:** `at_maxfromip`, `get_matching_ipcontrol`, a field in the IP record, and a new
  screen with the global limit.
- **PPP logons, `(PPP:user)`:** the class switch and the time records use the name behind the colon.
- **Debug log:** `DebugLog`, exported, is called at logon, logoff, class switches and every status but `CYCLE`.
- **Activation:** one check for all DialSoft products. Without a code it counts trial days in a
  record of its own, not from the dates in the configuration.
- Channel reset hook (`ctrl_reset`), `logit` (`dial.log`), 11 functions exported instead of 3.
- `check_users` tests `state & LINECTL` and `>=`, like the DOS version.

As in the older versions, `every_2minutes` can mail a system notice to the vendor (`INT:` address).

The match proves code and data, not names of locals, comments or layout. The DLL was not run on a BBS. The archive was
only read, nothing outside this directory was changed, and nothing was committed.
