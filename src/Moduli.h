#pragma once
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
        { "Bogaudio-Additator", "ADDITATOR", "ADDITATOR", {"FREQ", "PARTIALS", "WIDTH", "OSK", "ESK", "AMP", "DECAY", "BALANCE", "FILTER", "PHASE", "FINE"}, {"FREQ", "PARTIALS", "WIDTH", "O-SKEW", "E-SKEW", "AMP", "DECAY", "BALANCE", "FILTER", "", "FINE"}, false, "labels_Additator_png" },
        { "Bogaudio-FMOp", "FM-OP", "FM", {"FM_RATIO", "FM_FINE", "FM_ATTACK", "FM_DECAY", "FM_SUSTAIN", "FM_RELEASE", "FM_DEPTH", "FM_FEEDBACK", "FM_LEVEL", "FM_ENV_TO_LEVEL", "FM_ENV_TO_FEEDBACK", "FM_ENV_TO_DEPTH"}, {"RATIO", "FINE", "ATTACK", "DECAY", "SUSTAIN", "RELEASE", "DEPTH", "FEEDBACK", "LEVEL"}, false, "labels_FMOp_png" },
        { "Bogaudio-Sine", "SINE", "SINE", {"SINE_FREQUENCY", "SINE_SLOW", "SINE_FM_DEPTH", "SINE_PHASE"}, {"FREQ", "", "FM", "PHASE"}, false, "labels_Sine_png" },
    };
    return infos;
}
