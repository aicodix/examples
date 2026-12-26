/*
Stereo FM demodulation example

Copyright 2019 Ahmet Inan <inan@aicodix.de>
*/

#include <algorithm>
#include <cmath>
#include <stdio.h>
#include <stdlib.h>
#include "complex.hh"
#include "ema.hh"
#include "fmd.hh"
#include "biquad.hh"
#include "phasor.hh"

template <typename CMPLX>
CMPLX input(int rate)
{
	unsigned char inp[2];
	if (fread_unlocked(inp, 2, 1, stdin) != 1)
		exit(0);
	static int samples = 0, clipped = 0, loud = 0;
	int level = std::max(abs(2 * inp[0] - 255), abs(2 * inp[1] - 255));
	clipped += level == 255;
	loud += level > 255 / 8;
	if (++samples >= rate) {
		if (clipped > samples / 1000)
			fprintf(stderr, "%.1f%% of the samples are overdriven, lower the gain!\n", (100. * clipped) / samples);
		else if (loud < samples / 1000)
			fprintf(stderr, "less than 1/8 of the range is used, raise the gain!\n");
		samples = clipped = loud = 0;
	}
	typename CMPLX::value_type
		real(inp[0]),
		imag(inp[1]),
		bias(127.5),
		scale(0.0078125);
	return scale * CMPLX(real - bias, imag - bias);
}

template <typename TYPE>
void output(TYPE out)
{
	if (fwrite_unlocked(&out, sizeof(out), 1, stdout) != 1)
		exit(0);
}

int region(const char *str)
{
	switch (atoi(str)) {
	case 1:
		// Europe and Asia: 50µs or 3183Hz
		return 3183;
	case 2:
		// The Americas: 75µs or 2122Hz
		return 2122;
	}
	return 15000;
}

int main(int argc, char **argv)
{
	if (argc != 5) {
		fprintf(stderr, "usage: %s IRATE MRATE ORATE REGION\n", argv[0]);
		return 1;
	}
	int irate = atoi(argv[1]);
	int mrate = atoi(argv[2]);
	int orate = atoi(argv[3]);
	int knee = region(argv[4]);
	typedef float value;
	typedef DSP::Complex<value> cmplx;
	DSP::BiquadCascade<cmplx, value, 2> iflp;
	iflp.lowpass(100000, irate);
	DSP::FMD3<cmplx> demod;
	demod.bandwidth(value(150000) / value(mrate));
	DSP::Biquad<value, value> notch;
	notch.notch(19000, mrate, 24);
	DSP::Phasor<cmplx> osc;
	osc.omega(19000, mrate);
	DSP::EMACascade<cmplx, value, 3> lowpass;
	lowpass.cutoff(200, mrate);
	DSP::BiquadCascade<cmplx, value, 4> aalp;
	int fmfc = 15000;
	int aafc = (orate * 9) / 20;
	if (aafc > fmfc)
		aafc = fmfc;
	aalp.lowpass(aafc, mrate);
	DSP::EMA<cmplx, value> deemp;
	deemp.cutoff(knee, mrate);
	DSP::EMA<cmplx, value> bias;
	bias.cutoff(30, orate);

	for (int i = 0, m = 0;; m -= mrate) {
		cmplx tmp(0);
		for (; m < mrate; m += orate, i -= irate) {
			cmplx iq(0);
			for (; i < irate; i += mrate) {
				iq = input<cmplx>(irate);
				iq = iflp(iq);
			}
			value phase = demod(iq);
			value mono = notch(phase);
			cmplx carrier = osc();
			cmplx pilot = lowpass(phase * conj(carrier));
			// double the 19kHz of the pilot to get the 38kHz of L-R
			cmplx twice = pilot * carrier * pilot * carrier;
			value side(0);
			// half of the nominal pilot, less than that is mono
			if (norm(pilot) > value(0.0005))
				side = value(-2) * mono * twice.imag() / norm(pilot);
			tmp = cmplx(mono + side, mono - side);
			tmp = aalp(tmp);
			tmp = deemp(tmp);
		}
		tmp -= bias(tmp);
		output(tmp);
	}
	return 0;
}

