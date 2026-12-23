#!/usr/bin/env bash
# Sine-Wave passo 5: correzione del collegamento Windows (stub del motore Surge). Non compila.
# Nella radice del repository: bash correggi_passo4.sh
set -euo pipefail
[ -f src/vcvhost/SurgeEngineStubs.cpp ] || { echo "Esegui dalla radice di Sine-Wave, dopo il passo 4"; exit 1; }
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
base64 -d > "$TMP/p.patch" <<'__PATCH__'
ZGlmZiAtLWdpdCBhL3NyYy92Y3Zob3N0L1N1cmdlRW5naW5lU3R1YnMuY3BwIGIvc3JjL3Zjdmhv
c3QvU3VyZ2VFbmdpbmVTdHVicy5jcHAKaW5kZXggNmJlMDVjNy4uNzk0NjVlZiAxMDA2NDQKLS0t
IGEvc3JjL3Zjdmhvc3QvU3VyZ2VFbmdpbmVTdHVicy5jcHAKKysrIGIvc3JjL3Zjdmhvc3QvU3Vy
Z2VFbmdpbmVTdHVicy5jcHAKQEAgLTYsNyArNiw3IEBAIGludCBhbGlhc193YXZlc19jb3VudCgp
IHsgcmV0dXJuIDE7IH0KIGludCBlbnNlbWJsZV9zdGFnZV9jb3VudCgpIHsgcmV0dXJuIDE7IH0K
IHN0ZDo6c3RyaW5nIGVuc2VtYmxlX3N0YWdlX25hbWUoaW50KSB7IHJldHVybiAiIjsgfQogI2lu
Y2x1ZGUgPHN0cmluZz4KLXN0cnVjdCBTdXJnZVN0b3JhZ2U7IHN0cnVjdCBPc2NpbGxhdG9yU3Rv
cmFnZTsgc3RydWN0IEZ4U3RvcmFnZTsgdW5pb24gcGRhdGE7IGNsYXNzIE9zY2lsbGF0b3I7IGNs
YXNzIEVmZmVjdDsKK2NsYXNzIFN1cmdlU3RvcmFnZTsgc3RydWN0IE9zY2lsbGF0b3JTdG9yYWdl
OyBzdHJ1Y3QgRnhTdG9yYWdlOyB1bmlvbiBwZGF0YTsgY2xhc3MgT3NjaWxsYXRvcjsgY2xhc3Mg
RWZmZWN0OwogLy8gTm9uIHNlcnZvbm8gYSBNaXhlciBlIEZpbHRlcjogb3NjaWxsYXRvcmkgZWQg
ZWZmZXR0aSBub24gdmVuZ29ubyBtYWkgY3JlYXRpCiBPc2NpbGxhdG9yKiBzcGF3bl9vc2MoaW50
LCBTdXJnZVN0b3JhZ2UqLCBPc2NpbGxhdG9yU3RvcmFnZSosIHBkYXRhKiwgdW5zaWduZWQgY2hh
ciopIHsgcmV0dXJuIG51bGxwdHI7IH0KIEVmZmVjdCogc3Bhd25fZWZmZWN0KGludCwgU3VyZ2VT
dG9yYWdlKiwgRnhTdG9yYWdlKiwgcGRhdGEqKSB7IHJldHVybiBudWxscHRyOyB9Cg==
__PATCH__
git apply --check "$TMP/p.patch"
git apply "$TMP/p.patch"
git add src/vcvhost/SurgeEngineStubs.cpp
git commit -qm "Correzione stub motore Surge per Windows"
git push
echo "FATTO: correzione salvata su GitHub."
