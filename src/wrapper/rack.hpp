#pragma once
#include "VcvWrapper.hpp"
#include <string>
#include <memory>

// Macro vuote per ignorare la GUI VCV Rack nei sorgenti dei moduli
#define NVG_ALIGN_LEFT 0
namespace rack {
    namespace app {
        inline constexpr float RACK_GRID_WIDTH = 15.0f;
        inline constexpr float RACK_GRID_HEIGHT = 380.0f;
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
