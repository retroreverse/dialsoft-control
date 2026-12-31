"""Function by function comparison of the original and the built DIALCTRL.DLL, for work on src/.

    python3 -I tools/funcdiff.py                 one line for each function that differs
    python3 -I tools/funcdiff.py name [name...]  the instructions that differ (-a: the whole original listing)

Addresses are replaced by names, or by the text they point to.  The archive has no link map of this build (the
one beside it is of 1999), so the original gets our names: exports by name, the other functions by order and
similarity, the data by what the paired instructions refer to.
The activation functions (SECRET) are never listed, only whether they match."""
import bisect, collections, difflib, re, struct, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parents[1]
JUMPS = '-j' in sys.argv
SECRET = {'dialact', 'check_gen'}


class Image:
    def __init__(self, path):
        self.path, self.b = path, path.read_bytes()
        b, pe = self.b, struct.unpack_from('<I', self.b, 60)[0]
        count, opt = struct.unpack_from('<H', b, pe + 6)[0], struct.unpack_from('<H', b, pe + 20)[0]
        self.base = struct.unpack_from('<I', b, pe + 52)[0]
        self.sec = {}
        for i in range(count):
            p = pe + 24 + opt + 40 * i
            vs, rva, size, raw = struct.unpack_from('<4I', b, p + 8)
            self.sec[b[p:p + 8].rstrip(b'\0').decode()] = (self.base + rva, size, raw, vs)
        self.relocs = set()
        _, size, p, _ = self.sec['.reloc']; end = p + size
        while p + 8 <= end:
            page, n = struct.unpack_from('<2I', b, p)
            if n < 8: break
            self.relocs |= {self.base + page + (e & 4095) for e, in struct.iter_unpack('<H', b[p + 8:p + n]) if e >> 12}
            p += n
        self.code, self.csize = self.sec['CODE'][:2]
        self.imports = {}
        raw = self.off(self.base + struct.unpack_from('<I', b, pe + 24 + 104)[0])
        while True:
            look, _, _, name, thunk = struct.unpack_from('<5I', b, raw)
            if not name: break
            i = 0
            while v := struct.unpack_from('<I', b, self.off(self.base + (look or thunk)) + 4 * i)[0]:
                q = self.off(self.base + v) + 2
                self.imports[self.base + thunk + 4 * i] = b[q:b.index(b'\0', q)].decode().lstrip('_'); i += 1
            raw += 20
        # A switch: jmp [reg*4+table], often after mov reg8,[reg+index], where the bytes of index precede the table.
        self.tables, first = {}, {}
        for r in self.relocs:
            if self.incode(r) and b[(q := self.off(r)) - 3:q - 1] == b'\xff\x24':
                table = self.dword(r)
                n = 0
                while table + 4 * n in self.relocs and self.incode(self.dword(table + 4 * n)) and table + 4 * n not in first: n += 1
                self.tables[table] = 4 * n
                if b[q - 9] == 0x8a and r - 7 in self.relocs: self.tables[self.dword(r - 7)] = table - self.dword(r - 7)

    def off(self, va):
        for a, size, raw, _ in self.sec.values():
            if a <= va < a + size: return raw + va - a

    def incode(self, va): return self.code <= va < self.code + self.csize

    def dword(self, va): return struct.unpack_from('<I', self.b, self.off(va))[0]

    def dis(self, a, e):
        """Instructions of a..e; the jump tables are left out."""
        out, spans, p = [], [], a
        for t, n in sorted(self.tables.items()):
            if a <= t < e:
                spans.append((p, t)); p = t + n
                what = 'targets' if t in self.relocs else 'index'
                out.append((t, n, f'table {what} {n} ' + ('' if what == 'targets' else ' '.join(map(str, self.b[self.off(t):self.off(t) + n])))))
        spans.append((p, e))
        for s, q in spans:
            if q <= s: continue
            text = subprocess.run(['objdump', '-d', '-M', 'intel', '-w', '--insn-width=12', f'--start-address={s}', f'--stop-address={q}',
                                   str(self.path)], capture_output=True, text=True).stdout
            for m in re.finditer(r'^\s*([0-9a-f]+):\t((?:[0-9a-f]{2} )+)\s*\t?(.*)$', text, re.M):
                out.append((int(m[1], 16), len(m[2].split()), re.sub(r'\s+', ' ', m[3].split('#')[0].strip())))
        return sorted(out)


class Module(Image):
    def __init__(self, path, starts=None, names=None):
        super().__init__(path)
        self.names = names or {}
        self.starts = starts

    def symbol(self, va):
        i = bisect.bisect_right(self.data, (va, '~')) - 1
        if i < 0: return None
        a, name = self.data[i]
        size = {'config': 0x1000, 'mcontrol': 0x41, 'g_buffer1': 2000}.get(name) or self.data[i + 1][0] - a if i + 1 < len(self.data) else 0
        return None if va - a >= size else name + (f'+{va - a:x}' if va > a else '')

    def text(self, va):
        if va in self.imports: return '&' + self.imports[va]
        if self.incode(va):
            i = bisect.bisect_right(self.starts, va) - 1
            if i >= 0 and self.starts[i] == va and va in self.names: return self.names.get(va, f'f{va:x}')
            j = self.off(va)
            if self.b[j:j + 2] == b'\xff\x25': return '&' + self.imports.get(self.dword(va + 2), '?')
            return 'CODE'
        o = self.off(va)
        a, size, raw, vs = self.sec['DATA']
        name = self.symbol(va)
        if o is not None and a <= va < a + size:
            s = self.b[o:self.b.index(b'\0', o)]
            if s and len(s) < 2000 and all(32 <= c < 127 or c in (9, 10, 13) for c in s): return repr(s.decode()[:60])
        if name: return name
        if o is None: return f'D?'
        a, size, raw, vs = self.sec['DATA']
        if not a <= va < a + size: return 'D?'
        s = self.b[o:self.b.index(b'\0', o)]
        if s and len(s) < 2000 and all(32 <= c < 127 or c in (9, 10, 13) for c in s): return repr(s.decode()[:60])
        return 'DATA'

    def listing(self, a, e, asm=None):
        regs, out = {}, []
        for va, n, s in asm or self.dis(a, e):
            hit = [r for r in range(va, va + n) if r in self.relocs]
            if s.startswith('table'): out.append((va, s)); continue
            if s.startswith(('call 0x', 'jmp 0x')) or re.match(r'j\w+ 0x', s):
                t = int(s.split('0x')[1], 16)
                if a <= t < e: out.append((va, s.split()[0] + (f' +{t - a:x}' if JUMPS else ' +'))); continue
                j = self.off(t)
                if j and self.b[j:j + 2] == b'\xff\x25': out.append((va, s.split()[0] + ' ' + self.imports.get(self.dword(t + 2), '?')))
                else: out.append((va, s.split()[0] + ' ' + self.text(t)))
                continue
            m = re.match(r'mov (e\w\w),0x([0-9a-f]+)$', s)
            val = [self.dword(r) for r in hit]
            if m and hit: regs[m[1]] = val[0]
            else:
                for r, v in list(regs.items()):
                    s2 = re.search(r'\[' + r + r'(?:([+-])0x([0-9a-f]+))?\]', s)
                    if s2:
                        d = int(s2[2] or '0', 16) * (-1 if s2[1] == '-' else 1)
                        s = s.replace(s2[0], '[@' + self.text(v + d) + (f'{d:+x}' if self.text(v + d) in ('DATA', 'D?') else '') + ']')
                w = re.match(r'(?:mov|lea|xor|add|sub|pop|imul|movsx|movzx|and|or|inc|dec) (e\w\w)\b', s)
                if w and w[1] in regs: del regs[w[1]]
            for v in val:
                s = re.sub(r'(ds:)?0x%x\b' % v, lambda _: self.text(v), s)
            if out and any('call dialact' in t for _, t in out[-2:]): s = re.sub(r'0x[0-9a-f]+$', '(hidden)', s) if s.startswith('cmp') else s
            out.append((va, s))
        return out


def publics(path, image):
    """{address: name} of the code in a TLINK32 map."""
    names = {}
    for m in re.finditer(r'^ 0001:([0-9A-F]{8})\s+(?:Idle\s+)?(\S+)', path.read_text().split('Publics by Value')[1], re.M):
        names.setdefault(image.code + int(m[1], 16), m[2].removeprefix('_'))
    image.data = sorted({(image.sec['DATA'][0] + int(m[1], 16), m[2].removeprefix('_')) for m in
                         re.finditer(r'^ 0002:([0-9A-F]{8})\s+(?:Idle\s+)?(\S+)', path.read_text().split('Publics by Value')[1], re.M)})
    return names


def functions(M):
    """Start of every function from dialact to the runtime library."""
    first, last = min(M.names), min(v for v, n in M.names.items() if n.startswith('@__InitExcept'))
    first = min(v for v in M.names if v >= M.code + 0x120)
    lin = M.dis(first, last)
    ends = {va + n for va, n, s in lin if re.match(r'(ret|jmp|table)', s)} | {first}
    for e in list(ends):                                # between two modules: zeros up to the next multiple of 4
        if e & 3 and not any(M.b[M.off(e):M.off(e | 3) + 1]): ends.add((e | 3) + 1)
    tabled = {t + i for t, n in M.tables.items() for i in range(0, n, 4)}
    starts = {int(s.split()[1], 16) for _, _, s in lin if re.match(r'call 0x[0-9a-f]+$', s)}
    starts |= {M.dword(r) for r in M.relocs - tabled if M.incode(M.dword(r))}
    starts = {s for s in starts if first <= s < last and s in ends and s not in M.tables} | {v for v in M.names if first <= v < last}
    M.starts = sorted(starts) + [last]
    M.funcs = []
    for a, e in zip(M.starts, M.starts[1:]):
        while M.b[M.off(e - 1)] == 0 and M.b[M.off(a)]: e -= 1
        M.funcs.append((M.names.get(a), a, e if M.b[M.off(e - 1)] in (0xc3, 0xcc) else e + 1))


def load():
    B = Module(HERE / 'out/dialctrl.DLL', [], {}); B.names = publics(HERE / 'out/DIALCTRL.MAP', B); functions(B)
    A = Module(HERE / 'ref/dialctrl.DLL', [], {}); A.names, A.data = exports(A), []
    A.names[min(v for v in B.names if v >= B.code + 0x120) - B.code + A.code] = 'first'   # the start-up code is the same
    last = min(v for v, n in B.names.items() if n.startswith('@__InitExcept'))
    rule = b''.join(b'.' if any(r <= v < r + 4 for r in B.relocs) else re.escape(B.b[B.off(v):B.off(v) + 1]) for v in range(last, last + 48))
    A.names[A.code + re.search(rule, A.b[A.off(A.code):], re.S).start()] = '@__InitExcept'
    functions(A)
    A.funcs = [(None if n == 'first' else n, a, e) for n, a, e in A.funcs]
    return A, B


def exports(M):
    p = M.off(M.base + struct.unpack_from('<I', M.b, struct.unpack_from('<I', M.b, 60)[0] + 24 + 96)[0])
    count, table, names, ordinals = struct.unpack_from('<4I', M.b, p + 24)
    out = {}
    for i in range(count):
        q = M.off(M.base + M.dword(M.base + names + 4 * i))
        va = M.base + M.dword(M.base + table + 4 * struct.unpack_from('<H', M.b, M.off(M.base + ordinals) + 2 * i)[0])
        if M.incode(va): out[va] = M.b[q:M.b.index(b'\0', q)].decode().removeprefix('_')
    return out


def name_data(A, B, named):
    """Give the data of A the names of B, by a vote of the instructions that agree in the paired functions."""
    votes = collections.defaultdict(collections.Counter)
    for _, a, b in named:
        x, y = A.dis(*a), B.dis(*b)
        shape = lambda M, l: [re.sub(r'0x[0-9a-f]{6,}', '@', s) for _, _, s in l]
        for i, j, n in difflib.SequenceMatcher(None, shape(A, x), shape(B, y), False).get_matching_blocks():
            if n < 3: continue
            for (v, k, _), (w, _, _) in zip(x[i:i + n], y[j:j + n]):
                for d in range(k):
                    if v + d in A.relocs and w + d in B.relocs:
                        t, u = A.dword(v + d), B.dword(w + d)
                        i0 = bisect.bisect_right(B.data, (u, '~')) - 1
                        if i0 >= 0 and not B.incode(u): votes[B.data[i0][1]][t - (u - B.data[i0][0])] += 1
    A.data = sorted((c.most_common(1)[0][0], n) for n, c in votes.items())
    for M in (A, B): M.data.append((M.sec['DATA'][0] + M.sec['DATA'][3], 'end'))


def align(A, B):
    """Pair the functions: publics by name, the static ones between them by order and similarity."""
    def key(M, a, e): return collections.Counter(re.sub(r"'.*'|\+?0x[0-9a-f]+|DATA|CODE", '', s) for _, _, s in M.dis(a, e))
    def sim(x, y):
        t = sum(x.values()) + sum(y.values())
        r = 2 * sum((x & y).values()) / t if t else 0
        return r ** 2 * min(t, 60)
    xs = [(n, a, e, key(A, a, e)) for n, a, e in A.funcs]
    ys = [(n, a, e, key(B, a, e)) for n, a, e in B.funcs]
    n, m = len(xs), len(ys)
    S = [[0] * (m + 1) for _ in range(n + 1)]
    W = [[(1e4 if x[0] and x[0] == y[0] else 0 if x[0] else sim(x[3], y[3])) for y in ys] for x in xs]
    for i in range(n - 1, -1, -1):
        for j in range(m - 1, -1, -1): S[i][j] = max(S[i + 1][j], S[i][j + 1], S[i + 1][j + 1] + W[i][j])
    i = j = 0; pairs = []
    while i < n and j < m:
        if W[i][j] > 0 and S[i][j] == S[i + 1][j + 1] + W[i][j]: pairs.append((xs[i][:3], ys[j][:3])); i += 1; j += 1
        elif S[i][j] == S[i + 1][j]: i += 1
        else: j += 1
    return pairs


def main():
    want = [a for a in sys.argv[1:] if a[0] != '-']
    A, B = load()
    pairs = align(A, B)
    statics = re.findall(r'^static (?!.*;)[^=\n]*?(\w+)\(', ''.join((HERE / 'src' / f).read_text() for f in ('CTRL.C', 'RADIUS.C', 'CTRL2.C')), re.M)
    unnamed = [f for f in B.funcs if not f[0]]
    if len(unnamed) == len(statics): B.names.update({f[1]: n for f, n in zip(unnamed, statics)})
    elif not want: print(f'{len(unnamed)} static functions built, {len(statics)} in the source')
    named = []
    for a, b in pairs:
        name = b[0] or B.names.get(b[1]) or f'static_{a[1]:x}'
        A.names[a[1]] = B.names[b[1]] = name
        named.append((name, a[1:], b[1:]))
    name_data(A, B, named)
    same = 0
    for name, a, b in named:
        if want and name not in want and f'{a[0]:x}' not in want: continue
        if want and name in SECRET: print(name, 'is not listed'); continue
        x, y = A.listing(*a), B.listing(*b)
        X, Y = [s for _, s in x], [s for _, s in y]
        if not want:
            if X == Y and a[1] - a[0] == b[1] - b[0]:
                p, q = A.off(a[0]), B.off(b[0])
                skip = {r - a[0] + i for r in A.relocs if a[0] <= r < a[1] for i in range(4)}
                skip |= {v - a[0] + i for v, s in x if re.match(r'call (?!D\?|\+)', s) for i in range(1, 5)}
                bad = [i for i in range(a[1] - a[0]) if A.b[p + i] != B.b[q + i] and i not in skip]
                if not bad: same += 1
                else: print(f'{name:22} {a[0]:x} same instructions, bytes differ at {" ".join(f"{a[0] + i:x}" for i in bad[:8])}')
                continue
            r = difflib.SequenceMatcher(None, X, Y, False).ratio()
            print(f'{name:22} {a[0]:x} {a[1] - a[0]:5}/{b[1] - b[0]:<5} {r:.3f}')
            continue
        print(f'==== {name}: original {a[0]:x} {a[1] - a[0]} bytes, built {b[0]:x} {b[1] - b[0]} bytes')
        if '-a' in sys.argv:
            for v, s in x: print(f'{v:x}  {s}')
            continue
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, X, Y, False).get_opcodes():
            if tag == 'equal':
                keep = X[i1:i2]
                if len(keep) > 6: keep = keep[:3] + [f'... {len(keep) - 6}'] + keep[-3:]
                for s in keep: print('    ' + s)
            else:
                for k in range(i1, i2): print(f'  - {X[k]}    ; {x[k][0]:x}')
                for k in range(j1, j2): print(f'  + {Y[k]}')
    lone = {n or f'{a:x}': (a, e) for n, a, e in A.funcs if a not in {x[0] for _, x, _ in named}}
    for name in set(want) & set(lone):
        if name in SECRET: print(name, 'is not listed'); continue
        print(f'==== {name}: original only, {lone[name][0]:x}')
        for v, s in A.listing(*lone[name]): print(f'{v:x}  {s}')
    if not want:
        pa, pb = {a[0] for _, a, _ in named}, {b[0] for _, _, b in named}
        print(f'{same} of {len(A.funcs)} functions same')
        print('original without partner:', *(f'{n or "static"}@{a:x}({e - a})' for n, a, e in A.funcs if a not in pa))
        print('built without partner:', *(n or B.names.get(a, f'{a:x}') for n, a, e in B.funcs if a not in pb))


if __name__ == '__main__': main()
