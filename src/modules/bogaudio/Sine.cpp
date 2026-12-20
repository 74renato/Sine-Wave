
#include "Sine.hpp"

#define WAVE "wave"
#define FM_MODE "fm_mode"
#define LINEAR_MODE "linear_mode"

json_t* Sine::saveToJson(json_t* root) {
	root = VCOBase::saveToJson(root);
	json_object_set_new(root, WAVE, json_integer((int)_wave));
	json_object_set_new(root, FM_MODE, json_boolean(_fmLinearMode));
	json_object_set_new(root, LINEAR_MODE, json_boolean(_linearMode));
	return root;
}

void Sine::loadFromJson(json_t* root) {
	VCOBase::loadFromJson(root);

	json_t* w = json_object_get(root, WAVE);
	if (w) {
		_wave = (Wave)json_integer_value(w);
		if (!(_wave == TRIANGLE_WAVE || _wave == SAW_WAVE || _wave == RAMP_WAVE || _wave == SQUARE_WAVE || _wave == PULSE_25_WAVE || _wave == PULSE_10_WAVE)) {
			_wave = SINE_WAVE;
		}
	}

	json_t* fm = json_object_get(root, FM_MODE);
	if (fm) {
		_fmLinearMode = json_is_true(fm);
	}

	json_t* l = json_object_get(root, LINEAR_MODE);
	if (l) {
		_linearMode = json_is_true(l);
	}
}

bool Sine::active() {
	return outputs[OUT_OUTPUT].isConnected();
}

void Sine::modulate() {
	_slowMode = params[SLOW_PARAM].getValue() > 0.5f;
	_fmDepth = params[FM_DEPTH_PARAM].getValue();
}

void Sine::modulateChannel(int c) {
	VCOBase::modulateChannel(c);
	Engine& e = *_engines[c];

	_outputScale = 1.0f;
	e.sawActive = false;
	e.squareActive = false;
	switch (_wave) {
		case SAW_WAVE: {
			e.sawActive = true;
			break;
		}
		case RAMP_WAVE: {
			e.sawActive = true;
			_outputScale = -1.0f;
			break;
		}
		case SQUARE_WAVE: {
			e.squareActive = true;
			e.square.setPulseWidth(e.squarePulseWidthSL.next(0.5f), _dcCorrection);
			break;
		}
		case PULSE_25_WAVE: {
			e.squareActive = true;
			e.square.setPulseWidth(e.squarePulseWidthSL.next(0.25f), _dcCorrection);
			break;
		}
		case PULSE_10_WAVE: {
			e.squareActive = true;
			e.square.setPulseWidth(e.squarePulseWidthSL.next(0.1f), _dcCorrection);
			break;
		}
		default: {
		}
	}
	e.triangleActive = _wave == TRIANGLE_WAVE;
	e.sineActive = _wave == SINE_WAVE;
}

void Sine::processChannel(const ProcessArgs& args, int c) {
	Engine& e = *_engines[c];

	float phaseOffset = params[PHASE_PARAM].getValue();
	if (inputs[PHASE_INPUT].isConnected()) {
		phaseOffset *= clamp(inputs[PHASE_INPUT].getPolyVoltage(c) / 5.0f, -1.0f, 1.0f);
	}
	e.additionalPhaseOffset = -phaseOffset * 0.5f * Phasor::cyclePhase;

	VCOBase::processChannel(args, c);

	outputs[OUT_OUTPUT].setChannels(_channels);
	outputs[OUT_OUTPUT].setVoltage(_outputScale * (e.squareOut + e.sawOut + e.triangleOut + e.sineOut), c);
}

