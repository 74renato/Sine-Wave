#pragma once

#include <random>
#ifdef ARCH_WIN
#include <ctime>
#endif

#include "base.hpp"

namespace bogaudio {
namespace dsp {

class Seeds {
private:
	std::mt19937 _generator;
	Seeds() {
#ifdef ARCH_WIN
		_generator.seed(static_cast<unsigned int>(std::time(nullptr)));
#else
		std::random_device rd;
		_generator.seed(rd());
#endif
	}
	unsigned int _next() { return _generator(); }

public:
	Seeds(const Seeds&) = delete;
	void operator=(const Seeds&) = delete;
	static Seeds& getInstance() {
		static Seeds instance;
		return instance;
	}

	static unsigned int next() { return getInstance()._next(); }
};

struct NoiseGenerator : Generator {
	std::minstd_rand _generator;

	NoiseGenerator() : _generator(Seeds::next()) {}
};

struct WhiteNoiseGenerator : NoiseGenerator {
	std::uniform_real_distribution<float> _uniform;

	WhiteNoiseGenerator() : _uniform(-1.0f, 1.0f) {}

	float _next() override {
		return _uniform(_generator);
	}
};

} // namespace dsp
} // namespace bogaudio
