#!/usr/bin/env bash
# Aggiunge un modulo Bogaudio originale al plugin, compila, salva su GitHub.
#   bash tools/aggiungi_modulo.sh --audio VCO     (l'uscita va nell'audio)
#   bash tools/aggiungi_modulo.sh LFO             (solo pannello, fuori dall'audio)
set -euo pipefail
cd "$(dirname "$0")/.."
SOLO_COPIA=0; AUDIO=0
while [[ "${1:-}" == --* ]]; do
    case "$1" in --solo-copia) SOLO_COPIA=1 ;; --audio) AUDIO=1 ;; *) echo "Opzione ignota: $1"; exit 1 ;; esac
    shift
done
[ $# -eq 1 ] || { echo "Uso: bash tools/aggiungi_modulo.sh [--audio] NomeModulo"; exit 1; }

COMMIT=656eaae458e045602dc974bae82e15a11e104958
BOG=${BOG_CACHE:-$HOME/.cache/BogaudioModules}
[ -d "$BOG/.git" ] || git clone -q https://github.com/bogaudio/BogaudioModules.git "$BOG"
git -C "$BOG" checkout -q $COMMIT

cp -r src/original "${TMPDIR:-/tmp}/original.bak.$$"
cp src/Moduli.h src/vcvhost/Registry*.inc "${TMPDIR:-/tmp}/original.bak.$$/" 2>/dev/null || true

command -v rsvg-convert >/dev/null || { sudo apt-get update -qq; sudo apt-get install -y -qq librsvg2-bin; }

python3 - "$BOG" "$1" "$AUDIO" <<'PY'
import os, re, shutil, sys
bog, name = sys.argv[1], sys.argv[2]
src, dst = bog + '/src', 'src/original/bogaudio/src'
shared = {'module', 'widgets', 'menu', 'param_quantities', 'skins', 'utils', 'rack_overrides', 'bogaudio'}
if not os.path.isfile(f'{src}/{name}.cpp'):
    near = [f[:-4] for f in os.listdir(src) if f.endswith('.cpp') and name.lower() in f.lower()]
    sys.exit(f'Modulo {name} non trovato. Simili: {", ".join(near) or "nessuno"}')

os.makedirs(dst, exist_ok=True)
shutil.copytree(src + '/dsp', dst + '/dsp', dirs_exist_ok=True)
shutil.copytree(bog + '/lib', dst + '/../lib', dirs_exist_ok=True)
for f in os.listdir(bog):
    if f.startswith('LICENSE'): shutil.copy(f'{bog}/{f}', dst + '/..')

def deps(n, seen):
    """File del modulo e quelli di primo livello da cui dipende."""
    if n in seen: return
    seen.add(n)
    for ext in ('.hpp', '.cpp'):
        p = f'{src}/{n}{ext}'
        if n == 'bogaudio' and ext == '.cpp': continue   # elenca tutti i moduli
        if os.path.isfile(p):
            shutil.copy(p, dst)
            for inc in re.findall(r'#include\s+"(\w+)\.hpp"', open(p, encoding='utf-8').read()):
                deps(inc, seen)

for n in sorted(shared): deps(n, set())
table = 'src/original/moduli.txt'
rows = [l.rstrip('\n').split('|') for l in open(table)] if os.path.isfile(table) else []
if name not in [r[0] for r in rows]:
    known = {
      'Additator': ('ADDITATOR', 'ADDITATOR',
          'FREQ,PARTIALS,WIDTH,OSK,ESK,AMP,DECAY,BALANCE,FILTER,PHASE,FINE',
          'FREQ,PARTIALS,WIDTH,O-SKEW,E-SKEW,AMP,DECAY,BALANCE,FILTER,,FINE'),
      'FMOp': ('FM-OP', 'FM',
          'FM_RATIO,FM_FINE,FM_ATTACK,FM_DECAY,FM_SUSTAIN,FM_RELEASE,FM_DEPTH,FM_FEEDBACK,FM_LEVEL,FM_ENV_TO_LEVEL,FM_ENV_TO_FEEDBACK,FM_ENV_TO_DEPTH',
          'RATIO,FINE,ATTACK,DECAY,SUSTAIN,RELEASE,DEPTH,FEEDBACK,LEVEL'),
      'Sine': ('SINE', 'SINE', 'SINE_FREQUENCY,SINE_SLOW,SINE_FM_DEPTH,SINE_PHASE', 'FREQ,,FM,PHASE'),
    }
    title, prefix, ids, labels = known.get(name, (name.upper(), name.upper(), '', ''))
    rows.append([name, title, prefix, ids, labels, sys.argv[3]])

sources, includes, entries, infos = [], [], [], []
for name_, title, prefix, ids, labels, audio in rows:
    files = set()
    deps(name_, files)
    code = open(f'{src}/{name_}.cpp', encoding='utf-8').read()
    models = re.findall(r'(model\w+)\s*=\s*(?:bogaudio::)?createModel<\s*[\w:]+\s*,\s*[\w:]+\s*>\(\s*"([^"]+)"', code)
    if not models: sys.exit(f'{name_}.cpp: definizione del modulo non riconosciuta')
    for f in sorted(files - shared):
        if f != 'bogaudio' and os.path.isfile(f'{src}/{f}.cpp') and f not in sources: sources.append(f)
    includes.append(f'#include "{name_}.hpp"')
    q = lambda s: '{' + ', '.join(f'"{x}"' for x in s.split(',')) + '}' if s else '{}'
    for i, (symbol, slug) in enumerate(models):
        entries.append(f'    if (slug == "{slug}") return std::make_unique<Host>({symbol});')
        suffix = '' if i == 0 else f'_{i + 1}'
        infos.append(f'        {{ "{slug}", "{title}{suffix}", "{prefix}{suffix}", {q(ids)}, {q(labels)}, {"true" if audio == "1" else "false"}, "labels_{name_}_png" }},')

def write(path, text):
    open(path, 'w').write(text)
 # etichette e scale originali del modulo, senza sfondo, bordi, prese e marchio
import subprocess, xml.etree.ElementTree as ET
ET.register_namespace('', 'http://www.w3.org/2000/svg')
ET.register_namespace('xlink', 'http://www.w3.org/1999/xlink')
panels = 'assets/panels'
os.makedirs(panels, exist_ok=True)
for old in os.listdir(panels): os.remove(f'{panels}/{old}')
DROP = {'module-background', 'module-border-inner', 'module-border-middle', 'module-border-outer',
        'background-fill', 'output-background', 'input-background', 'input-background-filler', 'brand'}
def classes(e): return set(e.get('class', '').split())
def has_jack_label(e): return any(classes(x) & {'input-label', 'output-label'} for x in e.iter())
def label_art(svg, out):
    tree = ET.parse(f'{bog}/res/{svg}.svg'); root = tree.getroot()
    for child in list(root):
        if classes(child) & DROP or (child.tag.endswith('}g') and has_jack_label(child)):
            root.remove(child)
    tmp = f'{panels}/_tmp.svg'; tree.write(tmp)
    subprocess.run(['rsvg-convert', '-z', '4', tmp, '-o', f'{panels}/labels_{out}.png'], check=True)
    os.remove(tmp)
for r in rows:
    code = open(f'{src}/{r[0]}.cpp', encoding='utf-8').read()
    m = re.search(r'setPanel\(box\.size,\s*"(\w+)"', code)
    label_art(m.group(1) if m else r[0], r[0])
write(table, ''.join('|'.join(r) + '\n' for r in rows))
write('src/original/moduli.cmake', 'set(VCV_MODULE_SOURCES\n' + ''.join(f'    ${{BOG}}/{s}.cpp\n' for s in sources) + ')\n')
write('src/vcvhost/RegistryIncludes.inc', '\n'.join(includes) + '\n')
write('src/vcvhost/RegistryEntries.inc', '\n'.join(entries) + '\n')
write('src/Moduli.h', '''#pragma once
// Generato da tools/aggiungi_modulo.sh
#include <string>
#include <vector>

struct ModuleInfo {
    const char* slug;
    const char* title;
    const char* prefix;
    std::vector<const char*> ids, labels;
    bool audio;
    const char* panel;
};

inline const std::vector<ModuleInfo>& moduleInfos()
{
    static const std::vector<ModuleInfo> infos {
''' + '\n'.join(infos) + '''
    };
    return infos;
}
''')
PY

[ $SOLO_COPIA -eq 1 ] && exit 0

if ! dpkg -s libxrandr-dev libasound2-dev libxinerama-dev >/dev/null 2>&1; then
    sudo apt-get update -qq
    sudo apt-get install -y -qq libasound2-dev libfreetype-dev libfontconfig1-dev libx11-dev libxext-dev \
        libxrandr-dev libxinerama-dev libxcursor-dev libxcomposite-dev libgl1-mesa-dev
fi
if ! { cmake -S . -B build -DCMAKE_BUILD_TYPE=Release >/dev/null && cmake --build build --target SineWave_VST3 -j2; }; then
    echo
    echo "COMPILAZIONE FALLITA: niente e' stato salvato su GitHub. Copia l'errore in chat."
    echo "Per annullare il modulo: git checkout -- src && git clean -fd src"
    exit 1
fi

git add src tools assets/panels CMakeLists.txt AGENTS.md assets/Source
git diff --cached --quiet || git commit -qm "Moduli VCV originali: $1"
git push
echo "FATTO: $1 compilato e salvato su GitHub."
