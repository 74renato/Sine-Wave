#!/usr/bin/env bash
# Sine-Wave passo 3: grafica Buchla con posizioni, dimensioni ed etichette originali. Non compila.
# Nella radice del repository: bash installa_passo3.sh
set -euo pipefail
[ -f tools/aggiungi_modulo.sh ] || { echo "Esegui dalla radice di Sine-Wave, dopo il passo 2"; exit 1; }
[ ! -f src/gui/RackView.h ] || { echo "Passo 3 gia' installato"; exit 1; }
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
base64 -d > "$TMP/p.patch" <<'__PATCH__'
ZGlmZiAtLWdpdCBhL0NNYWtlTGlzdHMudHh0IGIvQ01ha2VMaXN0cy50eHQKaW5kZXggMzk0ZmY2
MC4uZjIwMWZiYyAxMDA2NDQKLS0tIGEvQ01ha2VMaXN0cy50eHQKKysrIGIvQ01ha2VMaXN0cy50
eHQKQEAgLTkxLDYgKzkxLDExIEBAIHRhcmdldF9jb21waWxlX29wdGlvbnModmN2X29yaWdpbmFs
IFBSSVZBVEUgJDwkPENYWF9DT01QSUxFUl9JRDpNU1ZDPjovdXRmLTggL1pjCiBzZXRfdGFyZ2V0
X3Byb3BlcnRpZXModmN2X29yaWdpbmFsIFBST1BFUlRJRVMgUE9TSVRJT05fSU5ERVBFTkRFTlRf
Q09ERSBPTikKIHRhcmdldF9saW5rX2xpYnJhcmllcyh2Y3Zfb3JpZ2luYWwgUFVCTElDIGphbnNz
b24pCiAKKyMgRXRpY2hldHRlIG9yaWdpbmFsaSBkZWkgbW9kdWxpIChnZW5lcmF0ZSBpbiBhc3Nl
dHMvcGFuZWxzKQorZmlsZShHTE9CIFJBQ0tfUE5HIENPTkZJR1VSRV9ERVBFTkRTICR7Q01BS0Vf
Q1VSUkVOVF9TT1VSQ0VfRElSfS9hc3NldHMvcGFuZWxzLyoucG5nKQoranVjZV9hZGRfYmluYXJ5
X2RhdGEocmFja19hc3NldHMgSEVBREVSX05BTUUgUmFja0Fzc2V0cy5oIE5BTUVTUEFDRSBSYWNr
QXNzZXRzIFNPVVJDRVMgJHtSQUNLX1BOR30pCitzZXRfdGFyZ2V0X3Byb3BlcnRpZXMocmFja19h
c3NldHMgUFJPUEVSVElFUyBQT1NJVElPTl9JTkRFUEVOREVOVF9DT0RFIE9OKQorCiBqdWNlX2Fk
ZF9wbHVnaW4oU2luZVdhdmUKICAgICBDT01QQU5ZX05BTUUgIkc3NFJlbmF0byIKICAgICBJU19T
WU5USCBUUlVFCkBAIC0xMzMsNiArMTM4LDcgQEAgdGFyZ2V0X2xpbmtfbGlicmFyaWVzKFNpbmVX
YXZlIFBSSVZBVEUKICAgICBqdWNlOjpqdWNlX3JlY29tbWVuZGVkX2x0b19mbGFncwogICAgIGp1
Y2U6Omp1Y2VfcmVjb21tZW5kZWRfd2FybmluZ19mbGFncwogICAgIHZjdl9vcmlnaW5hbAorICAg
IHJhY2tfYXNzZXRzCiAgICAgamFuc3NvbgogICAgIHNzdC1iYXNpYy1ibG9ja3MKICAgICBzc3Qt
ZmlsdGVycwpkaWZmIC0tZ2l0IGEvYXNzZXRzL1NvdXJjZS9TeW50aE1vZHVsZVBhbmVsLmggYi9h
c3NldHMvU291cmNlL1N5bnRoTW9kdWxlUGFuZWwuaAppbmRleCAxMzRhNTNkLi41MTY4YTFlIDEw
MDY0NAotLS0gYS9hc3NldHMvU291cmNlL1N5bnRoTW9kdWxlUGFuZWwuaAorKysgYi9hc3NldHMv
U291cmNlL1N5bnRoTW9kdWxlUGFuZWwuaApAQCAtMzcsNiArMzcsOSBAQCBwdWJsaWM6CiANCiAg
ICAgU3ludGhUaGVtZSBnZXRUaGVtZSgpIGNvbnN0IG5vZXhjZXB0IHsgcmV0dXJuIGN1cnJlbnRU
aGVtZTsgfQ0KIA0KKyAgICAvLyBmYWxzZTogbmllbnRlIGNvcm5pY2Ugc2VyaWdyYWZhdGEgbmUn
IHRpdG9sbyAobGUgZXRpY2hldHRlIHN0YW5ubyBzdSB0dXR0byBpbCBwYW5uZWxsbykNCisgICAg
dm9pZCBzZXRGcmFtZVZpc2libGUoYm9vbCB2aXNpYmxlKSB7IGZyYW1lVmlzaWJsZSA9IHZpc2li
bGU7IHJlcGFpbnQoKTsgfQ0KKw0KICAgICB2b2lkIHNldFNlY3Rpb25UaXRsZShjb25zdCBqdWNl
OjpTdHJpbmcmIG5ld1RpdGxlKQ0KICAgICB7DQogICAgICAgICB0aXRsZSA9IG5ld1RpdGxlOw0K
QEAgLTE5Miw3ICsxOTUsNyBAQCBwdWJsaWM6CiAgICAgICAgICAgICBqdWNlOjpqbWF4KDEwLjBm
LCBmcmFtZVJpZ2h0IC0gZnJhbWVMZWZ0KSwNCiAgICAgICAgICAgICBqdWNlOjpqbWF4KDEwLjBm
LCBmcmFtZUJvdHRvbSAtIGZyYW1lVG9wKSk7DQogDQotICAgICAgICBpZiAoaXNCdWNobGEpDQor
ICAgICAgICBpZiAoaXNCdWNobGEgJiYgZnJhbWVWaXNpYmxlKQ0KICAgICAgICAgew0KICAgICAg
ICAgICAgIGNvbnN0IGF1dG8gaW5rQ29sb3VyID0ganVjZTo6Q29sb3VyKDB4ZmYxYTE5MTgpOw0K
ICAgICAgICAgICAgIGNvbnN0IGZsb2F0IGNvcm5lclIgPSA2LjVmOw0KQEAgLTI0Miw3ICsyNDUs
NyBAQCBwdWJsaWM6CiAgICAgICAgICAgICAgICAgZy5kcmF3Um91bmRlZFJlY3RhbmdsZShzaWxr
UmVjdCwgY29ybmVyUiwgc3Ryb2tlVyk7DQogICAgICAgICAgICAgfQ0KICAgICAgICAgfQ0KLSAg
ICAgICAgZWxzZQ0KKyAgICAgICAgZWxzZSBpZiAoISBpc0J1Y2hsYSkNCiAgICAgICAgIHsNCiAg
ICAgICAgICAgICBhdXRvIHNpbGtDb2xvdXIgPSBqdWNlOjpDb2xvdXIoMHhmZmU2ZTFkNik7DQog
DQpAQCAtMjg1LDYgKzI4OCw3IEBAIHByaXZhdGU6CiAgICAganVjZTo6U3RyaW5nIHRpdGxlOw0K
ICAgICBpbnQgY29sdW1uczsNCiAgICAgYm9vbCBoYXNTY3Jld3M7DQorICAgIGJvb2wgZnJhbWVW
aXNpYmxlID0gdHJ1ZTsNCiAgICAgU3ludGhUaGVtZSBjdXJyZW50VGhlbWUgPSBTeW50aFRoZW1l
OjpNb29nOw0KICAgICBqdWNlOjpJbWFnZSBjYWNoZWRUZXh0dXJlOw0KICAgICBqdWNlOjpJbWFn
ZSBjYWNoZWRTY3Jld0NhcDsNCmRpZmYgLS1naXQgYS9zcmMvTW9kdWxlUmFjay5oIGIvc3JjL01v
ZHVsZVJhY2suaAppbmRleCBhOWY4ZWNkLi5mNTA5ODc1IDEwMDY0NAotLS0gYS9zcmMvTW9kdWxl
UmFjay5oCisrKyBiL3NyYy9Nb2R1bGVSYWNrLmgKQEAgLTUwLDYgKzUwLDMxIEBAIHB1YmxpYzoK
ICAgICAgICAgfQogICAgIH0KIAorICAgIHN0cnVjdCBQYXRjaFBvaW50IHsganVjZTo6U3RyaW5n
IG1vZHVsZTsganVjZTo6U3RyaW5nIG5hbWU7IGJvb2wgb3V0cHV0OyBpbnQgaW5kZXg7IH07CisK
KyAgICAvLyBUdXR0aSBpIHB1bnRpIHBhdGNoIG9yaWdpbmFsaTogdm9jaSBwZXIgbGEgbWF0cmlj
ZSAobm9uIGNvbGxlZ2F0ZSkKKyAgICBzdGQ6OnZlY3RvcjxQYXRjaFBvaW50PiBwYXRjaFBvaW50
cygpIGNvbnN0CisgICAgeworICAgICAgICBzdGQ6OnZlY3RvcjxQYXRjaFBvaW50PiBwb2ludHM7
CisgICAgICAgIGZvciAoY29uc3QgYXV0byYgcyA6IHNsb3RzKQorICAgICAgICB7CisgICAgICAg
ICAgICBjb25zdCBhdXRvIGluID0gcy0+bW9kdWxlLT5pbnB1dE5hbWVzKCksIG91dCA9IHMtPm1v
ZHVsZS0+b3V0cHV0TmFtZXMoKTsKKyAgICAgICAgICAgIGZvciAoc2l6ZV90IGkgPSAwOyBpIDwg
aW4uc2l6ZSgpOyArK2kpICBwb2ludHMucHVzaF9iYWNrKHsgcy0+aW5mby50aXRsZSwgaW5baV0s
IGZhbHNlLCAoaW50KSBpIH0pOworICAgICAgICAgICAgZm9yIChzaXplX3QgaSA9IDA7IGkgPCBv
dXQuc2l6ZSgpOyArK2kpIHBvaW50cy5wdXNoX2JhY2soeyBzLT5pbmZvLnRpdGxlLCBvdXRbaV0s
IHRydWUsIChpbnQpIGkgfSk7CisgICAgICAgIH0KKyAgICAgICAgY29uc3QgY2hhciogbWl4ZXJJ
bltdID0geyAiT1NDIDEgTCIsICJPU0MgMSBSIiwgIk9TQyAyIEwiLCAiT1NDIDIgUiIsICJPU0Mg
MyBMIiwgIk9TQyAzIFIiIH07CisgICAgICAgIGZvciAoaW50IGkgPSAwOyBpIDwgNjsgKytpKSBw
b2ludHMucHVzaF9iYWNrKHsgIk1JWEVSIiwgbWl4ZXJJbltpXSwgZmFsc2UsIGkgfSk7CisgICAg
ICAgIGZvciAoaW50IGkgPSAwOyBpIDwgNDsgKytpKSBwb2ludHMucHVzaF9iYWNrKHsgIk1JWEVS
IiwgIk1vZHVsYXRvciAiICsganVjZTo6U3RyaW5nKGkgKyAxKSwgZmFsc2UsIDYgKyBpIH0pOwor
ICAgICAgICBwb2ludHMucHVzaF9iYWNrKHsgIk1JWEVSIiwgIkxlZnQiLCB0cnVlLCAwIH0pOwor
ICAgICAgICBwb2ludHMucHVzaF9iYWNrKHsgIk1JWEVSIiwgIlJpZ2h0IiwgdHJ1ZSwgMSB9KTsK
KyAgICAgICAgcG9pbnRzLnB1c2hfYmFjayh7ICJGSUxURVIiLCAiTGVmdCIsIGZhbHNlLCAwIH0p
OworICAgICAgICBwb2ludHMucHVzaF9iYWNrKHsgIkZJTFRFUiIsICJSaWdodCIsIGZhbHNlLCAx
IH0pOworICAgICAgICBmb3IgKGludCBpID0gMDsgaSA8IDQ7ICsraSkgcG9pbnRzLnB1c2hfYmFj
ayh7ICJGSUxURVIiLCAiTW9kdWxhdG9yICIgKyBqdWNlOjpTdHJpbmcoaSArIDEpLCBmYWxzZSwg
MiArIGkgfSk7CisgICAgICAgIHBvaW50cy5wdXNoX2JhY2soeyAiRklMVEVSIiwgIkxlZnQiLCB0
cnVlLCAwIH0pOworICAgICAgICBwb2ludHMucHVzaF9iYWNrKHsgIkZJTFRFUiIsICJSaWdodCIs
IHRydWUsIDEgfSk7CisgICAgICAgIHJldHVybiBwb2ludHM7CisgICAgfQorCiAgICAgaW50IHNp
emUoKSBjb25zdCB7IHJldHVybiAoaW50KSBzbG90cy5zaXplKCk7IH0KICAgICBjb25zdCBNb2R1
bGVJbmZvJiBpbmZvKGludCBpKSBjb25zdCB7IHJldHVybiBzbG90c1soc2l6ZV90KSBpXS0+aW5m
bzsgfQogICAgIHZjdmhvc3Q6Ok1vZHVsZSYgbW9kdWxlKGludCBpKSB7IHJldHVybiAqc2xvdHNb
KHNpemVfdCkgaV0tPm1vZHVsZTsgfQpkaWZmIC0tZ2l0IGEvc3JjL3Zjdmhvc3QvVmN2SG9zdC5j
cHAgYi9zcmMvdmN2aG9zdC9WY3ZIb3N0LmNwcAppbmRleCA5ZDQ2YzlmLi44YTZiMGUwIDEwMDY0
NAotLS0gYS9zcmMvdmN2aG9zdC9WY3ZIb3N0LmNwcAorKysgYi9zcmMvdmN2aG9zdC9WY3ZIb3N0
LmNwcApAQCAtNTcsNiArNTcsMTEgQEAgcHVibGljOgogICAgIGludCB3aWR0aEhwKCkgY29uc3Qg
b3ZlcnJpZGUgeyByZXR1cm4gKGludCkgKHdpZGdldC0+Ym94LnNpemUueCAvIFJBQ0tfR1JJRF9X
SURUSCk7IH0KICAgICBjb25zdCBzdGQ6OnZlY3RvcjxDb250cm9sPiYgY29udHJvbHMoKSBjb25z
dCBvdmVycmlkZSB7IHJldHVybiBsaXN0OyB9CiAgICAgY29uc3Qgc3RkOjp2ZWN0b3I8TGFtcD4m
IGxhbXBzKCkgY29uc3Qgb3ZlcnJpZGUgeyByZXR1cm4gbGFtcExpc3Q7IH0KKyAgICBzdGQ6OnZl
Y3RvcjxzdGQ6OnN0cmluZz4gb3V0cHV0TmFtZXMoKSBjb25zdCBvdmVycmlkZSB7CisgICAgICAg
IGF1dG8gbmFtZXMgPSBtb2R1bGUtPm91dHB1dE5hbWVzOworICAgICAgICBuYW1lcy5yZXNpemUo
bW9kdWxlLT5vdXRwdXRzLnNpemUoKSk7CisgICAgICAgIHJldHVybiBuYW1lczsKKyAgICB9CiAg
ICAgZmxvYXQgbGlnaHQoaW50IGlkKSBjb25zdCBvdmVycmlkZSB7IHJldHVybiBtb2R1bGUtPmxp
Z2h0c1tpZF0udmFsdWU7IH0KICAgICBzdGQ6OnZlY3RvcjxzdGQ6OnN0cmluZz4gaW5wdXROYW1l
cygpIGNvbnN0IG92ZXJyaWRlIHsKICAgICAgICAgYXV0byBuYW1lcyA9IG1vZHVsZS0+aW5wdXRO
YW1lczsKZGlmZiAtLWdpdCBhL3NyYy92Y3Zob3N0L1Zjdkhvc3QuaCBiL3NyYy92Y3Zob3N0L1Zj
dkhvc3QuaAppbmRleCA5ZjFkMDY0Li45YTE3MjI3IDEwMDY0NAotLS0gYS9zcmMvdmN2aG9zdC9W
Y3ZIb3N0LmgKKysrIGIvc3JjL3Zjdmhvc3QvVmN2SG9zdC5oCkBAIC0zNSw2ICszNSw3IEBAIHB1
YmxpYzoKICAgICB2aXJ0dWFsIGNvbnN0IHN0ZDo6dmVjdG9yPExhbXA+JiBsYW1wcygpIGNvbnN0
ID0gMDsKICAgICB2aXJ0dWFsIGZsb2F0IGxpZ2h0KGludCBpZCkgY29uc3QgPSAwOwogICAgIHZp
cnR1YWwgc3RkOjp2ZWN0b3I8c3RkOjpzdHJpbmc+IGlucHV0TmFtZXMoKSBjb25zdCA9IDA7Cisg
ICAgdmlydHVhbCBzdGQ6OnZlY3RvcjxzdGQ6OnN0cmluZz4gb3V0cHV0TmFtZXMoKSBjb25zdCA9
IDA7CiAgICAgdmlydHVhbCB2b2lkIHNldFNhbXBsZVJhdGUoZmxvYXQgc2FtcGxlUmF0ZSkgPSAw
OwogICAgIHZpcnR1YWwgdm9pZCBzZXRQYXJhbShpbnQgaWQsIGZsb2F0IHZhbHVlKSA9IDA7CiAg
ICAgdmlydHVhbCB2b2lkIHNldElucHV0KGludCBpZCwgZmxvYXQgdm9sdHMsIGJvb2wgY29ubmVj
dGVkKSA9IDA7CmRpZmYgLS1naXQgYS9zcmMvdmN2aG9zdC9yYWNrLmhwcCBiL3NyYy92Y3Zob3N0
L3JhY2suaHBwCmluZGV4IDU0MTY3MmMuLmE2MzczZDkgMTAwNjQ0Ci0tLSBhL3NyYy92Y3Zob3N0
L3JhY2suaHBwCisrKyBiL3NyYy92Y3Zob3N0L3JhY2suaHBwCkBAIC0xMjMsNyArMTIzLDExIEBA
IHN0cnVjdCBNb2R1bGUgewogICAgICAgICBpZiAoKGludCkgaW5wdXROYW1lcy5zaXplKCkgPD0g
aWQpIGlucHV0TmFtZXMucmVzaXplKGlkICsgMSk7CiAgICAgICAgIGlucHV0TmFtZXNbaWRdID0g
bmFtZTsKICAgICB9Ci0gICAgdm9pZCBjb25maWdPdXRwdXQoaW50LCBzdGQ6OnN0cmluZyA9ICIi
KSB7fQorICAgIHN0ZDo6dmVjdG9yPHN0ZDo6c3RyaW5nPiBvdXRwdXROYW1lczsKKyAgICB2b2lk
IGNvbmZpZ091dHB1dChpbnQgaWQsIHN0ZDo6c3RyaW5nIG5hbWUgPSAiIikgeworICAgICAgICBp
ZiAoKGludCkgb3V0cHV0TmFtZXMuc2l6ZSgpIDw9IGlkKSBvdXRwdXROYW1lcy5yZXNpemUoaWQg
KyAxKTsKKyAgICAgICAgb3V0cHV0TmFtZXNbaWRdID0gbmFtZTsKKyAgICB9CiAgICAgdm9pZCBj
b25maWdMaWdodChpbnQsIHN0ZDo6c3RyaW5nID0gIiIpIHt9CiAgICAgYm9vbCBpc0J5cGFzc2Vk
KCkgeyByZXR1cm4gZmFsc2U7IH0KICAgICB2aXJ0dWFsIH5Nb2R1bGUoKSA9IGRlZmF1bHQ7CmRp
ZmYgLS1naXQgYS90b29scy9hZ2dpdW5naV9tb2R1bG8uc2ggYi90b29scy9hZ2dpdW5naV9tb2R1
bG8uc2gKaW5kZXggNTkwY2UxMC4uYmVlYWE1MiAxMDA2NDQKLS0tIGEvdG9vbHMvYWdnaXVuZ2lf
bW9kdWxvLnNoCisrKyBiL3Rvb2xzL2FnZ2l1bmdpX21vZHVsby5zaApAQCAtMTksNiArMTksOCBA
QCBnaXQgLUMgIiRCT0ciIGNoZWNrb3V0IC1xICRDT01NSVQKIGNwIC1yIHNyYy9vcmlnaW5hbCAi
JHtUTVBESVI6LS90bXB9L29yaWdpbmFsLmJhay4kJCIKIGNwIHNyYy9Nb2R1bGkuaCBzcmMvdmN2
aG9zdC9SZWdpc3RyeSouaW5jICIke1RNUERJUjotL3RtcH0vb3JpZ2luYWwuYmFrLiQkLyIgMj4v
ZGV2L251bGwgfHwgdHJ1ZQogCitjb21tYW5kIC12IHJzdmctY29udmVydCA+L2Rldi9udWxsIHx8
IHsgc3VkbyBhcHQtZ2V0IHVwZGF0ZSAtcXE7IHN1ZG8gYXB0LWdldCBpbnN0YWxsIC15IC1xcSBs
aWJyc3ZnMi1iaW47IH0KKwogcHl0aG9uMyAtICIkQk9HIiAiJDEiICIkQVVESU8iIDw8J1BZJwog
aW1wb3J0IG9zLCByZSwgc2h1dGlsLCBzeXMKIGJvZywgbmFtZSA9IHN5cy5hcmd2WzFdLCBzeXMu
YXJndlsyXQpAQCAtNzYsMTAgKzc4LDMzIEBAIGZvciBuYW1lXywgdGl0bGUsIHByZWZpeCwgaWRz
LCBsYWJlbHMsIGF1ZGlvIGluIHJvd3M6CiAgICAgZm9yIGksIChzeW1ib2wsIHNsdWcpIGluIGVu
dW1lcmF0ZShtb2RlbHMpOgogICAgICAgICBlbnRyaWVzLmFwcGVuZChmJyAgICBpZiAoc2x1ZyA9
PSAie3NsdWd9IikgcmV0dXJuIHN0ZDo6bWFrZV91bmlxdWU8SG9zdD4oe3N5bWJvbH0pOycpCiAg
ICAgICAgIHN1ZmZpeCA9ICcnIGlmIGkgPT0gMCBlbHNlIGYnX3tpICsgMX0nCi0gICAgICAgIGlu
Zm9zLmFwcGVuZChmJyAgICAgICAge3sgIntzbHVnfSIsICJ7dGl0bGV9e3N1ZmZpeH0iLCAie3By
ZWZpeH17c3VmZml4fSIsIHtxKGlkcyl9LCB7cShsYWJlbHMpfSwgeyJ0cnVlIiBpZiBhdWRpbyA9
PSAiMSIgZWxzZSAiZmFsc2UifSB9fSwnKQorICAgICAgICBpbmZvcy5hcHBlbmQoZicgICAgICAg
IHt7ICJ7c2x1Z30iLCAie3RpdGxlfXtzdWZmaXh9IiwgIntwcmVmaXh9e3N1ZmZpeH0iLCB7cShp
ZHMpfSwge3EobGFiZWxzKX0sIHsidHJ1ZSIgaWYgYXVkaW8gPT0gIjEiIGVsc2UgImZhbHNlIn0s
ICJsYWJlbHNfe25hbWVffV9wbmciIH19LCcpCiAKIGRlZiB3cml0ZShwYXRoLCB0ZXh0KToKICAg
ICBvcGVuKHBhdGgsICd3Jykud3JpdGUodGV4dCkKKyAjIGV0aWNoZXR0ZSBlIHNjYWxlIG9yaWdp
bmFsaSBkZWwgbW9kdWxvLCBzZW56YSBzZm9uZG8sIGJvcmRpLCBwcmVzZSBlIG1hcmNoaW8KK2lt
cG9ydCBzdWJwcm9jZXNzLCB4bWwuZXRyZWUuRWxlbWVudFRyZWUgYXMgRVQKK0VULnJlZ2lzdGVy
X25hbWVzcGFjZSgnJywgJ2h0dHA6Ly93d3cudzMub3JnLzIwMDAvc3ZnJykKK0VULnJlZ2lzdGVy
X25hbWVzcGFjZSgneGxpbmsnLCAnaHR0cDovL3d3dy53My5vcmcvMTk5OS94bGluaycpCitwYW5l
bHMgPSAnYXNzZXRzL3BhbmVscycKK29zLm1ha2VkaXJzKHBhbmVscywgZXhpc3Rfb2s9VHJ1ZSkK
K2ZvciBvbGQgaW4gb3MubGlzdGRpcihwYW5lbHMpOiBvcy5yZW1vdmUoZid7cGFuZWxzfS97b2xk
fScpCitEUk9QID0geydtb2R1bGUtYmFja2dyb3VuZCcsICdtb2R1bGUtYm9yZGVyLWlubmVyJywg
J21vZHVsZS1ib3JkZXItbWlkZGxlJywgJ21vZHVsZS1ib3JkZXItb3V0ZXInLAorICAgICAgICAn
YmFja2dyb3VuZC1maWxsJywgJ291dHB1dC1iYWNrZ3JvdW5kJywgJ2lucHV0LWJhY2tncm91bmQn
LCAnaW5wdXQtYmFja2dyb3VuZC1maWxsZXInLCAnYnJhbmQnfQorZGVmIGNsYXNzZXMoZSk6IHJl
dHVybiBzZXQoZS5nZXQoJ2NsYXNzJywgJycpLnNwbGl0KCkpCitkZWYgaGFzX2phY2tfbGFiZWwo
ZSk6IHJldHVybiBhbnkoY2xhc3Nlcyh4KSAmIHsnaW5wdXQtbGFiZWwnLCAnb3V0cHV0LWxhYmVs
J30gZm9yIHggaW4gZS5pdGVyKCkpCitkZWYgbGFiZWxfYXJ0KHN2Zywgb3V0KToKKyAgICB0cmVl
ID0gRVQucGFyc2UoZid7Ym9nfS9yZXMve3N2Z30uc3ZnJyk7IHJvb3QgPSB0cmVlLmdldHJvb3Qo
KQorICAgIGZvciBjaGlsZCBpbiBsaXN0KHJvb3QpOgorICAgICAgICBpZiBjbGFzc2VzKGNoaWxk
KSAmIERST1Agb3IgKGNoaWxkLnRhZy5lbmRzd2l0aCgnfWcnKSBhbmQgaGFzX2phY2tfbGFiZWwo
Y2hpbGQpKToKKyAgICAgICAgICAgIHJvb3QucmVtb3ZlKGNoaWxkKQorICAgIHRtcCA9IGYne3Bh
bmVsc30vX3RtcC5zdmcnOyB0cmVlLndyaXRlKHRtcCkKKyAgICBzdWJwcm9jZXNzLnJ1bihbJ3Jz
dmctY29udmVydCcsICcteicsICc0JywgdG1wLCAnLW8nLCBmJ3twYW5lbHN9L2xhYmVsc197b3V0
fS5wbmcnXSwgY2hlY2s9VHJ1ZSkKKyAgICBvcy5yZW1vdmUodG1wKQorZm9yIHIgaW4gcm93czoK
KyAgICBjb2RlID0gb3BlbihmJ3tzcmN9L3tyWzBdfS5jcHAnLCBlbmNvZGluZz0ndXRmLTgnKS5y
ZWFkKCkKKyAgICBtID0gcmUuc2VhcmNoKHInc2V0UGFuZWxcKGJveFwuc2l6ZSxccyoiKFx3Kyki
JywgY29kZSkKKyAgICBsYWJlbF9hcnQobS5ncm91cCgxKSBpZiBtIGVsc2UgclswXSwgclswXSkK
IHdyaXRlKHRhYmxlLCAnJy5qb2luKCd8Jy5qb2luKHIpICsgJ1xuJyBmb3IgciBpbiByb3dzKSkK
IHdyaXRlKCdzcmMvb3JpZ2luYWwvbW9kdWxpLmNtYWtlJywgJ3NldChWQ1ZfTU9EVUxFX1NPVVJD
RVNcbicgKyAnJy5qb2luKGYnICAgICR7e0JPR319L3tzfS5jcHBcbicgZm9yIHMgaW4gc291cmNl
cykgKyAnKVxuJykKIHdyaXRlKCdzcmMvdmN2aG9zdC9SZWdpc3RyeUluY2x1ZGVzLmluYycsICdc
bicuam9pbihpbmNsdWRlcykgKyAnXG4nKQpAQCAtOTUsNiArMTIwLDcgQEAgc3RydWN0IE1vZHVs
ZUluZm8gewogICAgIGNvbnN0IGNoYXIqIHByZWZpeDsKICAgICBzdGQ6OnZlY3Rvcjxjb25zdCBj
aGFyKj4gaWRzLCBsYWJlbHM7CiAgICAgYm9vbCBhdWRpbzsKKyAgICBjb25zdCBjaGFyKiBwYW5l
bDsKIH07CiAKIGlubGluZSBjb25zdCBzdGQ6OnZlY3RvcjxNb2R1bGVJbmZvPiYgbW9kdWxlSW5m
b3MoKQpAQCAtMTIxLDcgKzE0Nyw3IEBAIGlmICEgeyBjbWFrZSAtUyAuIC1CIGJ1aWxkIC1EQ01B
S0VfQlVJTERfVFlQRT1SZWxlYXNlID4vZGV2L251bGwgJiYgY21ha2UgLS1idWlsCiAgICAgZXhp
dCAxCiBmaQogCi1naXQgYWRkIHNyYyB0b29scyBDTWFrZUxpc3RzLnR4dCBBR0VOVFMubWQKK2dp
dCBhZGQgc3JjIHRvb2xzIGFzc2V0cy9wYW5lbHMgQ01ha2VMaXN0cy50eHQgQUdFTlRTLm1kIGFz
c2V0cy9Tb3VyY2UKIGdpdCBkaWZmIC0tY2FjaGVkIC0tcXVpZXQgfHwgZ2l0IGNvbW1pdCAtcW0g
Ik1vZHVsaSBWQ1Ygb3JpZ2luYWxpOiAkMSIKIGdpdCBwdXNoCiBlY2hvICJGQVRUTzogJDEgY29t
cGlsYXRvIGUgc2FsdmF0byBzdSBHaXRIdWIuIgo=
__PATCH__
git apply --check "$TMP/p.patch"
command -v rsvg-convert >/dev/null || { sudo apt-get update -qq; sudo apt-get install -y -qq librsvg2-bin; }
git apply "$TMP/p.patch"
mkdir -p assets/panels src/gui

cat > src/gui/RackView.h <<'__FILE__'
#pragma once
// Disegno in unita' Rack (15 = 1 HP, altezza 380) con la grafica Buchla del progetto.
#include <JuceHeader.h>
#include <RackAssets.h>
#include "BuchlaGui.h"

inline juce::Image rackImage(const juce::String& resource)
{
    int size = 0;
    if (const char* data = RackAssets::getNamedResource(resource.toRawUTF8(), size))
        return juce::ImageCache::getFromMemory(data, size);
    return {};
}

// Knob Buchla di dimensione esatta (unita' Rack). Il LookAndFeel disegna con 4 px di margine:
// il componente e' piu' grande di 2 unita' per lato e disegnato a scala 2.
class RackKnob : public juce::Slider
{
public:
    explicit RackKnob(BuchlaKnobRole role) : laf(getBuchlaCapColor(role))
    {
        setSliderStyle(juce::Slider::RotaryVerticalDrag);
        setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(&laf);
        setRotaryParameters(juce::degreesToRadians(225.0f), juce::degreesToRadians(495.0f), true);
        setMouseDragSensitivity(250);
        setPopupDisplayEnabled(true, false, nullptr);
        setPaintingIsUnclipped(true);
    }
    ~RackKnob() override { setLookAndFeel(nullptr); }

private:
    BuchlaKnobLookAndFeel laf;
};

class RackView : public juce::Component
{
public:
    // Il pannello e' disegnato una volta sola e tenuto in cache: muovere un knob non lo ridisegna.
    RackView(int hp, const juce::String& labelsResource)
        : widthUnits((float) hp * 15.0f), panel("", 1, true, SynthTheme::Buchla), labels(rackImage(labelsResource))
    {
        setSize((int) widthUnits, 380);
        panel.setFrameVisible(false);
        panel.setInterceptsMouseClicks(false, false);
        panel.setBufferedToImage(true);
        addAndMakeVisible(panel);
        place(panel, 0.0f, 0.0f, widthUnits, 380.0f, 2);

        layer.owner = this;
        layer.setInterceptsMouseClicks(false, false);
        layer.setBufferedToImage(true);
        addAndMakeVisible(layer);
        place(layer, 0.0f, 0.0f, widthUnits, 380.0f, 3);
    }

    const float widthUnits;
    std::function<void()> onContextMenu;

    void mouseDown(const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu() && onContextMenu)
            onContextMenu();
    }

    // Etichette aggiuntive del modulo, in unita' Rack (per i moduli Surge)
    std::function<void(juce::Graphics&)> paintLabels;

    static void place(juce::Component& c, float x, float y, float w, float h, int precision = 8)
    {
        const int iw = juce::jmax(1, juce::roundToInt(w)), ih = juce::jmax(1, juce::roundToInt(h));
        c.setBounds(0, 0, iw * precision, ih * precision);
        c.setTransform(juce::AffineTransform::scale(w / (float) (iw * precision), h / (float) (ih * precision))
                           .translated(x, y));
    }

    // Knob con il diametro del widget originale
    static void placeKnob(RackKnob& k, float x, float y, float diameter)
    {
        place(k, x - 2.0f, y - 2.0f, diameter + 4.0f, diameter + 4.0f, 2);
    }

private:
    struct Layer : juce::Component
    {
        RackView* owner = nullptr;
        void paint(juce::Graphics& g) override
        {
            const float s = (float) getWidth() / owner->widthUnits;
            g.addTransform(juce::AffineTransform::scale(s));
            g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
            if (owner->labels.isValid())
                g.drawImage(owner->labels, 0.0f, 0.0f, owner->widthUnits, 380.0f, 0, 0,
                            owner->labels.getWidth(), owner->labels.getHeight());
            if (owner->paintLabels)
                owner->paintLabels(g);
        }
    };

    SynthModulePanel panel;
    juce::Image labels;
    Layer layer;
};
__FILE__

cat > src/ModuleGui.h <<'__FILE__'
#pragma once

#include <JuceHeader.h>
#include "gui/RackView.h"
#include "SynthOnOffButton.h"
#include "ModuleRack.h"

// Grafica Buchla del progetto; controlli, LED ed etichette alle posizioni del modulo originale.
class ModuleGui : public RackView, private juce::Timer
{
public:
    ModuleGui(juce::AudioProcessorValueTreeState& apvts, ModuleRack& rack, int index)
        : RackView(rack.module(index).widthHp(), rack.info(index).panel), module(rack.module(index))
    {
        const auto& info = rack.info(index);
        for (const auto& c : module.controls())
        {
            const auto id = ModuleRack::paramId(info, c.paramId);
            auto* parameter = apvts.getParameter(id);
            if (c.button)
            {
                auto* button = buttons.add(new SynthOnOffButton("", "", SynthOnOffButton::ButtonSize::Small,
                                                                SynthTheme::Buchla, BuchlaSwitchColor::Orange));
                button->setTooltip(c.name);
                addAndMakeVisible(button);
                place(*button, c.x, c.y, c.width, c.height, 1);
                const float low = c.minValue, high = c.maxValue;
                auto* link = links.add(new juce::ParameterAttachment(*parameter, [button, low](float v) {
                    button->setToggleState(v > low, juce::dontSendNotification);
                }));
                link->sendInitialUpdate();
                button->onClick = [link, parameter, low, high] {
                    const float v = parameter->convertFrom0to1(parameter->getValue());
                    link->setValueAsCompleteGesture(v >= high ? low : v + 1.0f);
                };
            }
            else
            {
                const auto name = c.paramId < (int) info.labels.size() && info.labels[(size_t) c.paramId][0]
                                      ? juce::String(info.labels[(size_t) c.paramId])
                                      : juce::String(c.name).toUpperCase();
                auto* knob = knobs.add(new RackKnob(role(name)));
                knob->setTooltip(c.name);
                addAndMakeVisible(knob);
                placeKnob(*knob, c.x, c.y, c.width);
                sliders.add(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, id, *knob));
            }
        }
        for (const auto& l : module.lamps())
        {
            auto* led = leds.add(new Led());
            addAndMakeVisible(led);
            place(*led, l.x, l.y, l.size, l.size, 4);
        }
        onContextMenu = [this] {
            build(module.menu()).showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this));
        };
        if (! leds.isEmpty())
            startTimerHz(30);
    }

private:
    struct Led : juce::Component
    {
        float level = 0.0f;
        void paint(juce::Graphics& g) override
        {
            auto b = getLocalBounds().toFloat().reduced(1.0f);
            g.setColour(juce::Colour(0xff1a1918));
            g.fillEllipse(b.expanded(1.0f));
            g.setColour(juce::Colour(0xff3a2a22).interpolatedWith(juce::Colour(0xffff7a2e), level));
            g.fillEllipse(b);
        }
    };

    static BuchlaKnobRole role(const juce::String& n)
    {
        if (n.contains("FREQ") || n.contains("FINE") || n.contains("RATIO")) return BuchlaKnobRole::Frequency;
        if (n.contains("FM") || n.contains("DEPTH") || n.contains("FEEDBACK")) return BuchlaKnobRole::Modulation;
        if (n.contains("ATTACK") || n.contains("DECAY") || n.contains("RELEASE")) return BuchlaKnobRole::EnvelopeTime;
        if (n.contains("LEVEL") || n.contains("AMP") || n.contains("GAIN") || n.contains("SUSTAIN")) return BuchlaKnobRole::Level;
        if (n.contains("FILTER")) return BuchlaKnobRole::Filter;
        return BuchlaKnobRole::HarmonicShape;
    }

    static juce::PopupMenu build(const std::vector<vcvhost::MenuEntry>& entries)
    {
        juce::PopupMenu menu;
        for (const auto& e : entries)
        {
            const auto label = juce::String::fromUTF8(e.label.c_str());
            if (! e.children.empty())
                menu.addSubMenu(label, build(e.children));
            else
                menu.addItem(label, true, e.checked, e.action);
        }
        return menu;
    }

    void timerCallback() override
    {
        for (int i = 0; i < leds.size(); ++i)
        {
            const float v = juce::jlimit(0.0f, 1.0f, module.light(module.lamps()[(size_t) i].lightId));
            if (v != leds[i]->level) { leds[i]->level = v; leds[i]->repaint(); }
        }
    }

    vcvhost::Module& module;
    juce::OwnedArray<RackKnob> knobs;
    juce::OwnedArray<SynthOnOffButton> buttons;
    juce::OwnedArray<Led> leds;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sliders;
    juce::OwnedArray<juce::ParameterAttachment> links;
};
__FILE__

cat > src/VcfGui.h <<'__FILE__'
#pragma once
// Mixer e Filter con le coordinate (mm) dei widget originali Surge XT.
#include <JuceHeader.h>
#include <cmath>
#include "VcfBridge.h"
#include "gui/RackView.h"

class VcfResponseDisplay : public juce::Component, private juce::Timer
{
public:
    explicit VcfResponseDisplay(juce::AudioProcessorValueTreeState& state)
        : apvts(state)
    {
        setInterceptsMouseClicks(false, false);
        startTimerHz(20);
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        g.setColour(juce::Colour(0xff080c12));
        g.fillRoundedRectangle(bounds, 3.0f);
        g.setColour(juce::Colour(0xff343b45));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 3.0f, 1.0f);

        auto plot = bounds.reduced(5.0f);
        auto title = plot.removeFromTop(15.0f);
        const int model = juce::roundToInt(
            apvts.getRawParameterValue("VCF_MODEL")->load());
        g.setColour(juce::Colour(0xff80b8f5));
        g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
        g.drawFittedText(VcfBridge::modelName(model), title.toNearestInt(),
                         juce::Justification::centred, 1);

        plot.removeFromTop(2.0f);
        for (int i = 1; i < 4; ++i)
        {
            const float x = plot.getX() + plot.getWidth() * i / 4.0f;
            g.setColour(juce::Colour(0xff303c4b));
            g.drawVerticalLine(juce::roundToInt(x), plot.getY(), plot.getBottom());
        }
        for (int i = 1; i < 4; ++i)
        {
            const float y = plot.getY() + plot.getHeight() * i / 4.0f;
            g.drawHorizontalLine(juce::roundToInt(y), plot.getX(), plot.getRight());
        }

        const float cutoff = juce::jlimit(
            20.0f, 18000.0f,
            261.625565f * std::pow(2.0f,
                apvts.getRawParameterValue("VCF_FREQUENCY")->load()));
        const float resonance = apvts.getRawParameterValue("VCF_RESONANCE")->load();
        const float peak = juce::jmap(resonance, 0.0f, 1.0f, 0.0f, 0.35f);
        const float logMin = std::log(20.0f);
        const float logMax = std::log(18000.0f);
        const int selectedModel = model;
        const int selectedSubtype = juce::roundToInt(
            apvts.getRawParameterValue("VCF_SUBTYPE")->load());
        const auto mode = modeForDisplay(selectedModel, selectedSubtype);

        juce::Path response;
        for (int i = 0; i <= 100; ++i)
        {
            const float xNorm = i / 100.0f;
            const float frequency = std::exp(juce::jmap(xNorm, logMin, logMax));
            const float octaveDistance = std::log2(frequency / cutoff);
            const float lowpass = 1.0f / std::sqrt(
                1.0f + std::pow(frequency / cutoff, 4.0f));
            const float highpass = 1.0f / std::sqrt(
                1.0f + std::pow(cutoff / frequency, 4.0f));
            float gain = lowpass;
            if (mode == VcfBridge::Mode::Highpass)
                gain = highpass;
            else if (mode == VcfBridge::Mode::Bandpass)
                gain = std::exp(-0.5f * octaveDistance * octaveDistance);
            else if (mode == VcfBridge::Mode::Notch)
                gain = juce::jlimit(0.05f, 1.0f,
                    std::abs(1.0f - std::exp(-0.5f * octaveDistance * octaveDistance)));
            else if (mode == VcfBridge::Mode::Bypass)
                gain = 1.0f;

            const float resonancePeak = peak * std::exp(
                -0.5f * octaveDistance * octaveDistance / 0.08f);
            const float yNorm = juce::jlimit(0.0f, 1.0f, gain + resonancePeak);
            const juce::Point<float> point(
                plot.getX() + xNorm * plot.getWidth(),
                plot.getBottom() - yNorm * plot.getHeight());
            if (i == 0)
                response.startNewSubPath(point);
            else
                response.lineTo(point);
        }

        g.setColour(juce::Colour(0xff31a5ff));
        g.strokePath(response, juce::PathStrokeType(1.5f));
    }

private:
    juce::AudioProcessorValueTreeState& apvts;

    void timerCallback() override { repaint(); }

    static VcfBridge::Mode modeForDisplay(int model, int subtype)
    {
        if (model == 0 || model == 26 || model == 27 || model == 32 || model == 41)
            return VcfBridge::Mode::Bypass;
        if (model == 34)
        {
            constexpr VcfBridge::Mode modes[] = {
                VcfBridge::Mode::Lowpass, VcfBridge::Mode::Highpass,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Notch,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Bypass,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Lowpass,
                VcfBridge::Mode::Highpass
            };
            return modes[juce::jlimit(0, 8, subtype)];
        }
        if (model == 33)
            return subtype == 2 || subtype == 3
                ? VcfBridge::Mode::Highpass : VcfBridge::Mode::Lowpass;
        if (model == 35)
        {
            if (subtype >= 4 && subtype <= 6)
                return VcfBridge::Mode::Highpass;
            if (subtype == 7 || subtype == 8)
                return VcfBridge::Mode::Bandpass;
            if (subtype == 9)
                return VcfBridge::Mode::Notch;
            return VcfBridge::Mode::Lowpass;
        }
        if (model == 42)
        {
            constexpr VcfBridge::Mode modes[] = {
                VcfBridge::Mode::Lowpass, VcfBridge::Mode::Highpass,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Notch,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Bypass
            };
            return modes[juce::jlimit(0, 5, subtype)];
        }
        if (model == 4 || model == 5 || model == 14 || model == 17
            || model == 20 || model == 29 || model == 37)
            return VcfBridge::Mode::Highpass;
        if (model == 6 || model == 19 || model == 22 || model == 23
            || model == 31 || model == 38 || model == 40)
            return VcfBridge::Mode::Bandpass;
        if (model == 7 || model == 18 || model == 21 || model == 24
            || model == 30 || model == 39)
            return VcfBridge::Mode::Notch;
        return VcfBridge::Mode::Lowpass;
    }
};

// Posizioni (mm) dei widget originali Surge XT, grafica Buchla del progetto.
class SurgeView : public RackView
{
public:
    SurgeView(juce::AudioProcessorValueTreeState& state, const juce::String& t)
        : RackView(12, ""), apvts(state)
    {
        title = t;
        paintLabels = [this](juce::Graphics& g) { text(g, title, 30.48f, 6.3f, 60.0f, 13.5f); };
    }

protected:
    static constexpr float mm = 75.0f / 25.4f;
    static float column(int k) { return 9.48f + 14.0f * (float) k; }

    void knob(const char* id, BuchlaKnobRole role, int size, float xmm, float ymm)
    {
        const float d = (float) size * mm;
        auto* k = knobs.add(new RackKnob(role));
        addAndMakeVisible(k);
        placeKnob(*k, xmm * mm - d * 0.5f, ymm * mm - d * 0.5f, d);
        sliders.add(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, id, *k));
    }

    static void text(juce::Graphics& g, const juce::String& s, float xmm, float baselinemm, float wmm,
                     float height = 9.0f, juce::Colour colour = juce::Colour(0xff1a1918))
    {
        g.setColour(colour);
        g.setFont(juce::FontOptions(height, juce::Font::bold));
        g.drawText(s, juce::Rectangle<float>((xmm - wmm * 0.5f) * mm, baselinemm * mm - height, wmm * mm, height + 1.0f),
                   juce::Justification::centredBottom, false);
    }

    juce::AudioProcessorValueTreeState& apvts;
    juce::String title;
    juce::OwnedArray<RackKnob> knobs;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sliders;
};

class MixerView : public SurgeView
{
public:
    explicit MixerView(juce::AudioProcessorValueTreeState& state) : SurgeView(state, "MIXER")
    {
        const char* ids[] = { "MIX_ADD_GAIN", "MIX_FMOP_GAIN", "MIX_SINE_GAIN", "MIX_NOISE_GAIN",
                              "MIX_RM_1X2_GAIN", "MIX_RM_2X3_GAIN", "MIX_NOISE_COLOR", "GAIN" };
        const BuchlaKnobRole roles[] = { BuchlaKnobRole::Level, BuchlaKnobRole::Level, BuchlaKnobRole::Level,
                                         BuchlaKnobRole::HarmonicShape, BuchlaKnobRole::Modulation,
                                         BuchlaKnobRole::Modulation, BuchlaKnobRole::Filter, BuchlaKnobRole::Level };
        for (int i = 0; i < 8; ++i)
            knob(ids[i], roles[i], 9, column(i % 4), i < 4 ? 38.5f : 56.5f);

        for (int i = 0; i < 6; ++i)
            for (int solo = 0; solo < 2; ++solo)
            {
                auto* b = buttons.add(new SynthOnOffButton(solo ? "S" : "M", "", SynthOnOffButton::ButtonSize::Small,
                                                           SynthTheme::Buchla,
                                                           solo ? BuchlaSwitchColor::Orange : BuchlaSwitchColor::Charcoal));
                addAndMakeVisible(b);
                place(*b, (lcdX + (float) i * lcdDx + 0.9f) * mm, (9.6f + (float) (solo + 1) * 3.98f - 0.6f) * mm,
                      (lcdDx - 1.8f) * mm, 3.4f * mm, 1);
                links.add(new juce::AudioProcessorValueTreeState::ButtonAttachment(
                    apvts, juce::String(solo ? "MIX_SOLO_" : "MIX_MUTE_") + juce::String(i + 1), *b));
            }

        const char* lcd[] = { "IN 1", "IN 2", "IN 3", "N", "1X2", "2x3" };
        const char* names[] = { "IN 1", "IN 2", "IN 3", "NOISE", "RM 1x2", "RM 2x3", "COLOR", "GAIN" };
        auto previous = paintLabels;
        paintLabels = [=](juce::Graphics& g) {
            previous(g);
            g.setColour(juce::Colour(0xff0a0a0a));
            g.fillRoundedRectangle(4.09f * mm, 8.6f * mm, 52.8f * mm, 21.9f * mm, 3.0f);
            for (int i = 0; i < 6; ++i)
                text(g, lcd[i], lcdX + ((float) i + 0.5f) * lcdDx, 12.6f, lcdDx, 8.0f, juce::Colour(0xffd8d5ce));
            for (int i = 0; i < 8; ++i)
                text(g, names[i], column(i % 4), (i < 4 ? 38.5f : 56.5f) + 8.573f, 14.0f);
        };
    }

private:
    static constexpr float lcdX = 5.09f, lcdDx = 8.46f;
    juce::OwnedArray<SynthOnOffButton> buttons;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ButtonAttachment> links;
};

class FilterView : public SurgeView
{
public:
    explicit FilterView(juce::AudioProcessorValueTreeState& state) : SurgeView(state, "FILTER"), display(state)
    {
        addAndMakeVisible(display);
        place(display, 4.98f * mm, 9.35f * mm, 51.0f * mm, 31.0f * mm, 1);
        knob("VCF_FREQUENCY", BuchlaKnobRole::Frequency, 16, 16.48f, 63.0f);
        knob("VCF_RESONANCE", BuchlaKnobRole::Filter, 9, column(2), 55.0f);
        knob("VCF_MIX", BuchlaKnobRole::Balance, 9, column(3), 55.0f);
        knob("VCF_IN_GAIN", BuchlaKnobRole::Level, 9, column(2), 71.0f);
        knob("VCF_OUT_GAIN", BuchlaKnobRole::Level, 9, column(3), 71.0f);
        onContextMenu = [this] { showOptionsMenu(apvts); };

        auto previous = paintLabels;
        paintLabels = [=](juce::Graphics& g) {
            previous(g);
            text(g, "FREQUENCY", 16.48f, 76.0f, 28.0f);
            text(g, "RES", column(2), 63.573f, 14.0f);
            text(g, "MIX", column(3), 63.573f, 14.0f);
            text(g, "DRIVE", column(2), 79.573f, 14.0f);
            text(g, "GAIN", column(3), 79.573f, 14.0f);
        };
    }

    // modello e sottotipo si scelgono anche cliccando sul display, come nell'originale
    void mouseDown(const juce::MouseEvent& e) override
    {
        const auto area = juce::Rectangle<float>(4.98f * mm, 9.35f * mm, 51.0f * mm, 35.5f * mm);
        if (e.mods.isPopupMenu() || area.contains(e.position))
            showOptionsMenu(apvts);
    }

private:
    VcfResponseDisplay display;

    void showOptionsMenu(juce::AudioProcessorValueTreeState& apvts)
    {
        juce::PopupMenu menu;
        juce::PopupMenu models;
        const int selectedModel = juce::roundToInt(
            apvts.getRawParameterValue("VCF_MODEL")->load());
        const auto& names = VcfBridge::filterModels();
        for (int i = 0; i < names.size(); ++i)
            models.addItem(i + 1, names[i], true, i == selectedModel);
        menu.addSubMenu("Filter model", models);

        juce::PopupMenu subtypes;
        const auto subtypeOptions = VcfBridge::subtypeNames(selectedModel);
        const int selectedSubtype = juce::roundToInt(
            apvts.getRawParameterValue("VCF_SUBTYPE")->load());
        for (int i = 0; i < static_cast<int>(subtypeOptions.size()); ++i)
            subtypes.addItem(100 + i, subtypeOptions[static_cast<size_t>(i)],
                             true, i == selectedSubtype);
        if (!subtypeOptions.empty())
            menu.addSubMenu("Filter subtype", subtypes);

        const int modelCount = names.size();
        const int subtypeCount = static_cast<int>(subtypeOptions.size());
        menu.showMenuAsync(
            juce::PopupMenu::Options().withTargetComponent(this),
            [state = &apvts, modelCount, subtypeCount](int result)
            {
                if (result >= 1 && result <= modelCount)
                {
                    const int model = result - 1;
                    setParameter(*state, "VCF_MODEL", static_cast<float>(model));
                    setParameter(*state, "VCF_SUBTYPE",
                                 static_cast<float>(defaultSubtypeForModel(model)));
                }
                else if (result >= 100 && result < 100 + subtypeCount)
                {
                    setParameter(*state, "VCF_SUBTYPE", static_cast<float>(result - 100));
                }
            });
    }

    static int defaultSubtypeForModel(int model)
    {
        return VcfBridge::defaultSubtypeForModel(model);
    }

    static void setParameter(juce::AudioProcessorValueTreeState& apvts,
                             const juce::String& parameterId, float value)
    {
        if (auto* parameter = apvts.getParameter(parameterId))
        {
            parameter->beginChangeGesture();
            parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
            parameter->endChangeGesture();
        }
    }
};
__FILE__

cat > src/PluginEditor.h <<'__FILE__'
#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ModuleGui.h"
#include "VcfGui.h"

// Due file di moduli verticali, senza spazi fra un modulo e l'altro.
class SineWaveAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SineWaveAudioProcessorEditor(SineWaveAudioProcessor&);
    ~SineWaveAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    float rowWidth(int row) const;

    SineWaveAudioProcessor& audioProcessor;
    juce::OwnedArray<ModuleGui> moduleGuis;
    MixerView mixer{ audioProcessor.apvts };
    FilterView filter{ audioProcessor.apvts };
    std::array<std::vector<RackView*>, 2> rows;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessorEditor)
};
__FILE__

cat > src/PluginEditor.cpp <<'__FILE__'
#include "PluginEditor.h"

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    for (int i = 0; i < audioProcessor.modules.size(); ++i)
    {
        auto* gui = moduleGuis.add(new ModuleGui(audioProcessor.apvts, audioProcessor.modules, i));
        addAndMakeVisible(gui);
        rows[0].push_back(gui);
    }
    addAndMakeVisible(mixer);
    addAndMakeVisible(filter);
    rows[1] = { &mixer, &filter };

    const float width = juce::jmax(rowWidth(0), rowWidth(1));
    setResizable(true, true);
    getConstrainer()->setFixedAspectRatio(width / 760.0);
    setResizeLimits(juce::roundToInt(width * 0.8f), 608, juce::roundToInt(width * 2.5f), 1900);
    setSize(juce::roundToInt(width * 1.2f), 912);
}

float SineWaveAudioProcessorEditor::rowWidth(int row) const
{
    float w = 0.0f;
    for (auto* view : rows[(size_t) row])
        w += view->widthUnits;
    return w;
}

void SineWaveAudioProcessorEditor::paint(juce::Graphics& g) { g.fillAll(juce::Colour(0xff151515)); }

void SineWaveAudioProcessorEditor::resized()
{
    const float width = juce::jmax(rowWidth(0), rowWidth(1));
    const float scale = juce::jmin((float) getWidth() / width, (float) getHeight() / 760.0f);
    for (int row = 0; row < 2; ++row)
    {
        float x = (width - rowWidth(row)) * 0.5f;
        for (auto* view : rows[(size_t) row])
        {
            view->setTransform(juce::AffineTransform::translation(x, 380.0f * (float) row).scaled(scale));
            x += view->widthUnits;
        }
    }
}
__FILE__

rm -f src/MixerGui.h
bash tools/aggiungi_modulo.sh --solo-copia Sine
git add -A src tools assets CMakeLists.txt
git commit -qm "Pannelli originali VCV, due file verticali"
git push
echo "FATTO: passo 3 salvato su GitHub."
