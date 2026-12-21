    if (slug == "Bogaudio-Additator") return std::make_unique<Host>(modelAdditator);
    if (slug == "Bogaudio-FMOp") return std::make_unique<Host>(modelFMOp);
    if (slug == "Bogaudio-Sine") return std::make_unique<Host>(modelSine);
