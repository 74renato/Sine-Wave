#pragma once
#include "VcvWrapper.hpp"
#include <string>
#include <memory>

// Intercetta le chiamate VCV Rack usate dai moduli Bogaudio
struct AppContext {
    struct Engine {
        float getSampleRate() { return VcvEngineContext::getSampleRate(); }
    };
    Engine engineInstance;
    Engine* engine = &engineInstance;
};

inline AppContext* APP = new AppContext();

// Macro vuote per ignorare la GUI VCV Rack nei sorgenti dei moduli
#define NVG_ALIGN_LEFT 0
namespace rack {
    namespace app {
        struct ModuleWidget {
            Module* module = nullptr;
            void setModule(Module* m) { module = m; }
        };
    }
    namespace widget { struct Widget {}; }
    namespace componentlibrary {}
    struct Model {};
    template <typename TModule, typename TWidget>
    Model* createModel(std::string slug) { return nullptr; }
}
using namespace rack;
using namespace rack::app;
using namespace rack::widget;
