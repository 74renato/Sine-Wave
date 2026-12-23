// Funzioni di sola visualizzazione dei nomi (oscillatore Alias, Twist, String, effetto Ensemble) e
// creazione di oscillatori/effetti: il motore Surge le dichiara ma Mixer e Filter non le usano.
#include <string>
const char* alias_wave_name[] = { "" };
int alias_waves_count() { return 1; }
int ensemble_stage_count() { return 1; }
std::string ensemble_stage_name(int) { return ""; }
#include <string>
struct SurgeStorage; struct OscillatorStorage; struct FxStorage; union pdata; class Oscillator; class Effect;
// Non servono a Mixer e Filter: oscillatori ed effetti non vengono mai creati
Oscillator* spawn_osc(int, SurgeStorage*, OscillatorStorage*, pdata*, unsigned char*) { return nullptr; }
Effect* spawn_effect(int, SurgeStorage*, FxStorage*, pdata*) { return nullptr; }
int stringosc_excitations_count() { return 1; }
std::string stringosc_excitation_name(int) { return ""; }
int twist_engines_count() { return 1; }
std::string twist_engine_name(int) { return ""; }
