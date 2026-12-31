# DialSoft CONTROL 2.0 (DOS) - DIALCTRL.DLL

    python3 build.py      clean build of work/ and DIALCTRL.DLL
    python3 compare.py    compares with the DLL extracted from the vendor archive; exit 0 = identical

* Target: DIALCTRL.DLL, 170133 bytes, SHA-256
  75451a22c468b0c42d855d73937740a4b84ad255855557e5c6a232313b4173c7, from DIALCTRL.ZIP inside
  "DialSoft CONTROL 2.0 DOS.zip". The archive also holds DIALCTRL.30 and DIALCTRL.625, builds of the
  same module for other host versions; they are not the target.
* Borland C++ 4.52 (BCC, TLINK 7.00), options from the Worldgroup 2.00 SDK's MAKDLL.CFG.
* Link: Phar Lap 286 3.12 C0PHDLL; CONTROL, CTRLEDIT, CTRLTIME; PHAPI, GALIMP, GMEIMP, GSBLIMP;
  /Twd /s /n. There is no FPDMY and no MATHH: the module has no floating point.
  The order GALIMP, GMEIMP, GSBLIMP gives the module reference table of the original.
* SRC/ has no inline assembly and nothing is patched after the link.

Behaviour of the original that is kept as it is:

* CONTROL.C, status_input: the configuration export does not reset the read position after the
  IP section, unlike the other sections.
* new_message, get_times and two text variables clear TIMSIZ (990) of the 1000 record bytes.
* every_2minutes mails a system notice to the vendor from demo copies.
* The names of functions, variables and fields are ours, except for the exports and SDK names.
