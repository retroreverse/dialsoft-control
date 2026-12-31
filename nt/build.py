"""Clean build of dialctrl.DLL (DialSoft CONTROL 4.0 NT, 1999-10-03) and comparison with the original.

    python3 build.py                 delete ref/, obj/, out/ and .wine/, rebuild everything, compare; exit 0 = identical
    python3 build.py quick           the same, but keep the Wine prefix
    python3 build.py try [options]   only compile, into obj/, with extra compiler options

Borland C++ 5.0 (BCC32, TLINK32) under Wine, in a private prefix of this folder.  libfaketime holds the clock at the
time of the original link, which TLINK32 writes in the PE header.  TLINK32's output is the DLL; nothing is changed
after the link.
"""
import io, os, re, shutil, subprocess, sys, time, zipfile
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent / 'tools'))
import installz

HERE = Path(__file__).resolve().parent
SRC, OBJ, OUT, REF, PREFIX = (HERE / n for n in ('src', 'obj', 'out', 'ref', '.wine'))
INC, LIB = HERE / 'vendor/inc', HERE / 'vendor/lib'     # Worldgroup 3 NT headers (1997); import libraries made by IMPLIB
DEDOS = Path.home().joinpath('agent/dedos')
BC = DEDOS / 'research/nt-gsbl/toolchain/BC50'
BCINC = DEDOS / 'research/nt-gsbl/toolchain/BC5/INCLUDE'          # the C and Win32 headers
FAKETIME = DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Sysop & Account Tools/'
               'DialSoft CONTROL/DialSoft CONTROL 4.0 NT.zip')
MEMBER = 'DIALCTRL.DLL'
DLL = 'dialctrl.DLL'                                    # as the vendor's link line had it: TLINK32 puts it in the export table
SHA = '5074404b6f56ee43b5fcd060533724407cc10f9d204b39e74ffaf47030da38ec'
LINKED = '1999-10-03 21:02:54'                          # PE header; also the time of the DLL in the archive

UNITS = ['CTRL', 'RADIUS', 'CTRL2']                      # link order
FLAGS = '-c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k-'.split()
LINK_FLAGS = '-Tpd -ap -c -m -V3.10'
TOOLS = {                                               # Borland C++ 5.0
    BC / 'BIN/bcc32.exe': '30740914bef5',
    BC / 'BIN/tlink32.exe': '811f05efdf6e',
    BC / 'LIB/c0d32.obj': 'b9055fd26dfc',
    BC / 'LIB/cw32mti.lib': 'f34b5be14c04',
    BC / 'LIB/import32.lib': 'fbea7a2ac0f8',
    LIB / 'wgserver.lib': '8b69ca2630fc1287',
    LIB / 'galgsbl.lib': '23572b94e8172e17',
    LIB / 'galme.lib': '9611f069da2bff2a',
}


def digest(path): return sha256(path.read_bytes()).hexdigest()


def win(path): return 'Z:' + str(path).replace('/', '\\')


def environment(fake=True):
    env = dict(os.environ, DISPLAY='', WAYLAND_DISPLAY='', WINEDEBUG='-all', WINEPREFIX=str(PREFIX), TZ='UTC',
               WINEDLLOVERRIDES='winemenubuilder.exe=d')
    if fake: env.update(LD_PRELOAD=str(FAKETIME), FAKETIME=LINKED, FAKETIME_DONT_FAKE_MONOTONIC='1')
    return env


def run(command, log, env):
    with log.open('wb') as out:                         # a file: Wine's services would keep a pipe open
        rc = subprocess.run([str(c) for c in command], cwd=HERE, env=env, stdin=subprocess.DEVNULL, stdout=out,
                            stderr=subprocess.STDOUT, timeout=300).returncode
    text = log.read_bytes().decode('latin1')
    if rc or re.search(r'^\s*(Error|Fatal)', text, re.M): 
        raise SystemExit(f'{log.name}: exit {rc}\n' + '\n'.join(l for l in text.splitlines() if re.match(r'(Error|Fatal|Invalid|\*\*\*)', l)))
    return [l.strip() for l in text.splitlines() if l.startswith('Warning')]


def stop_wine():
    """End the wineserver of this folder's prefix, and no other."""
    env = environment(False)
    assert env['WINEPREFIX'] == str(PREFIX)
    if PREFIX.exists():
        subprocess.run(['wineserver', '-k'], env=env, stderr=subprocess.DEVNULL)
        subprocess.run(['wineserver', '-w'], env=env, stderr=subprocess.DEVNULL, timeout=60)


def extract(folder):
    """Take the original DLL out of the release archive, which is only read; return its path."""
    path = folder / MEMBER
    with zipfile.ZipFile(ARCHIVE) as z: setup = z.read('NTCTRL.ZIP')
    with zipfile.ZipFile(io.BytesIO(setup)) as z: data = z.read('DATA.Z')
    path.write_bytes(installz.read(data, MEMBER))
    (folder / 'DIALCTRL.MAP').write_bytes(installz.read(data, 'DIALCTRL.MAP'))      # the vendor's own link map
    assert digest(path) == SHA, 'not the released DLL'
    return path


def check_inputs():
    for path, sha in TOOLS.items(): assert digest(path).startswith(sha), f'{path} is not the expected file'
    for line in (HERE / 'vendor/SHA256SUMS').read_text().splitlines():
        sha, name = line.split()
        assert digest(INC / name) == sha, name
    for path in sorted(SRC.iterdir()):                  # no assembler, no raw bytes, no placeholder names
        text = path.read_text('ascii')
        for what, rule in (('assembler', r'\b(_{0,2}asm|__emit__)\b'), ('raw bytes', r'\\x[0-9a-fA-F]'),
                           ('raw bytes', r'\b0[xX][0-9a-fA-F]+\w*\s*,\s*0[xX]'),
                           ('placeholder', r'\b(unk|bss|loc|sub|pad|byte|dword|off)_[0-9a-fA-F]*\d')):
            assert not re.search(rule, text), f'{path.name}: {what}'


def main():
    mode, extra = (sys.argv[1] if len(sys.argv) > 1 else ''), sys.argv[2:]
    check_inputs()
    stop_wine()
    for d in [REF, OBJ, OUT] + ([] if mode else [PREFIX]): shutil.rmtree(d, ignore_errors=True)
    for d in (REF, OBJ, OUT): d.mkdir()
    extract(REF)
    if not (PREFIX / 'system.reg').exists():
        PREFIX.mkdir(exist_ok=True)
        run(['wineboot', '-u'], OUT / 'WINEBOOT.LOG', environment(False))
        stop_wine()
    subprocess.Popen(['wineserver', '-p'], env=environment(), stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1)
    try:
        for unit in UNITS:
            warnings = run(['wine', BC / 'BIN/bcc32.exe', *FLAGS, *extra, *('-I' + win(d) for d in (SRC, INC, BCINC)),
                            '-o' + win(OBJ / f'{unit}.OBJ'), win(SRC / f'{unit}.C')], OBJ / f'{unit}.LOG', environment())
            print(f'{unit}: compiled, {len(warnings)} warnings')
        if mode == 'try': return 0
        libraries = [LIB / 'galme.lib', LIB / 'galgsbl.lib', BC / 'LIB/cw32mti.lib', BC / 'LIB/import32.lib',
                     LIB / 'wgserver.lib']              # this order decides the order of the imports
        objects = [BC / 'LIB/c0d32.obj', *(OBJ / f'{u}.OBJ' for u in UNITS)]
        (OUT / 'LINK.RSP').write_text(f'{LINK_FLAGS} {" ".join(map(win, objects))},{win(OUT / DLL)},'
                                      f'{win(OUT / "DIALCTRL.MAP")},+\n' + ' +\n'.join(map(win, libraries)) + '\n')
        run(['wine', BC / 'BIN/tlink32.exe', '@' + win(OUT / 'LINK.RSP')], OUT / 'LINK.LOG', environment())
        print('TLINK32: exit 0')
    finally:
        stop_wine()
    return subprocess.run([sys.executable, '-B', str(HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())
