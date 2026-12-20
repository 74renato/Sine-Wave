# Third-party source notices

The original module DSP is integrated from these upstream projects. Rack UI
code is excluded; module DSP and parameter behavior are retained.

## Bogaudio Modules

- Source: https://github.com/bogaudio/BogaudioModules
- Revision: `656eaae458e045602dc974bae82e15a11e104958`
- License: GPL-3.0-or-later. See [LICENSE](./LICENSE).
- The Additator, FM-OP, and Sine widget and model-registration code was removed
  from the imported module sources. Their processing code remains upstream
  derived.
- The bundled FFFT library retains its own license at
  `src/modules/bogaudio/lib/ffft/license.txt`.

## Surge XT for VCV Rack

- Source: https://github.com/surge-synthesizer/surge-rack
- Revision: `750f26c8fa2e9201c4184aab9b1f160337773e2f`
- License: GPL-3.0-or-later. See [LICENSE](./LICENSE).
- `Mixer.h` and `VCF.h` are imported unchanged; Rack integration is supplied by
  the local compatibility wrapper.
- Surge core submodule revision: `304f6dc27ad61686098e563611e1beb5163f5056`.

## SST dependencies

These dependencies are pinned in `CMakeLists.txt` and fetched at configure
time:

| Project | Revision | License |
| --- | --- | --- |
| sst-basic-blocks | `ae9c7e4f3ab58c9b26c5b45995a8adc16ec0830d` | GPL-3.0-or-later |
| sst-cpputils | `9418be4d6e059e236db43f99925f46492203ec55` | MIT |
| sst-filters | `9eb74b595c0fc244fdd67452fc17948edec4cf28` | GPL-3.0-or-later |
| sst-plugininfra | `49ee7eb761bc06d0c0a012659f975d59b868e3e8` | MIT for the used CPU-features source |
| sst-rackhelpers | `75c7b4efb5371d343f0f56fcfaec54cbd9ea3247` | MIT |

The fetched upstream projects contain their complete license texts. This
project also fetches JUCE 8.0.4 and Jansson 2.14 at configure time; their
upstream license files are included in those fetched source trees.
