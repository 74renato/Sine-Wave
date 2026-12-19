#include <stdio.h>
#include <math.h>

#include "table.hpp"

using namespace bogaudio::dsp;

namespace {

void applyHammingWindow(float* table, int length) {
	const float alpha = 0.54f;
	const float invAlpha = 1.0f - alpha;
	const float twoPIEtc = (float)(2.0 * M_PI / (float)length);
	for (int i = 0; i < length; ++i) {
		const float window = (float)(invAlpha * cos(twoPIEtc * (float)i + M_PI) + alpha);
		table[i] *= window;
	}
}

}

void Table::generate() {
	if (!_table) {
		_table = new float[_length] {};
		_generate();
	}
}


void SineTable::_generate() {
	const float twoPI = (float)(2.0 * M_PI);
	for (int i = 0, j = _length / 4; i <= j; ++i) {
		_table[i] = sinf(twoPI * (i / (float)_length));
	}
	for (int i = 1, j = _length / 4; i < j; ++i) {
		_table[i + j] = _table[j - i];
	}
	for (int i = 0, j = _length / 2; i < j; ++i) {
		_table[i + j] = -_table[i];
	}
}


void BlepTable::_generate() {
	// some amount of a sinc function.
	const float scaledPi = (float)(M_PI * 10.0);
	_table[_length / 2] = 0.0f;
	for (int i = 1, j = _length / 2; i < j; ++i) {
		float radians = scaledPi * (i / (float)j);
		_table[j + i] = sinf(radians) / radians;
	}

	// "integrate": FIXME: avoid magic normalization value.
	const float norm = _length / 40.0f;
	float sum = 0.0f;
	for (int i = _length / 2; i < _length; ++i) {
		sum += _table[i];
		_table[i] = sum / norm;
	}

	// offset.
	for (int i = _length / 2; i < _length; ++i) {
		_table[i] -= 1.0f; // assumes successful normalization to 1-ish.
	}

	// copy to first half of table.
	for (int i = 0, j = _length / 2; i < j; ++i) {
		_table[i] = -_table[_length - 1 - i];
	}

	// smooth it out even more.
	applyHammingWindow(_table, _length);
}
