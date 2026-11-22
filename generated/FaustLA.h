/* ------------------------------------------------------------
author: "Ali (simulation Claude)"
name: "LA500A"
Code generated with Faust 2.94.1 (https://faust.grame.fr)
Compilation options: -a /tmp/tmp.TrPqW0L6N5 -lang cpp -fpga-mem-th 4 -ct 1 -cn FaustLA -scn FaustBase -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0
------------------------------------------------------------ */

#ifndef  __FaustLA_H__
#define  __FaustLA_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustLA
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

static double FaustLA_faustpower2_f(double value_f) {
	return value_f * value_f;
}
static double FaustLA_faustpower8_f(double value_f) {
	return value_f * value_f * value_f * value_f * value_f * value_f * value_f * value_f;
}
static double FaustLA_faustpower4_f(double value_f) {
	return value_f * value_f * value_f * value_f;
}

class FaustLA : public FaustBase {
	
 private:
	
	int fSampleRate;
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	FAUSTFLOAT fCheckbox0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fCheckbox1;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fEntry1;
	double fConst4;
	double fConst5;
	double fConst6;
	double fConst7;
	double fRec6[2];
	double fConst8;
	double fRec7[2];
	double fConst9;
	double fConst10;
	double fConst11;
	double fConst12;
	double fRec8[2];
	double fConst13;
	double fRec9[2];
	double fConst14;
	double fRec10[2];
	double fConst15;
	double fConst16;
	FAUSTFLOAT fCheckbox2;
	double fRec0[2];
	double fConst17;
	double fRec1[2];
	double fConst18;
	double fConst19;
	double fRec2[2];
	double fRec11[2];
	double fRec12[2];
	double fRec13[2];
	double fRec14[2];
	double fRec15[2];
	double fRec3[2];
	double fRec4[2];
	double fRec5[2];
	double fConst20;
	double fRec16[2];
	double fRec17[2];
	double fConst21;
	double fRec18[2];
	double fVec0[2];
	double fConst22;
	double fRec19[2];
	double fRec20[2];
	double fRec21[2];
	double fRec22[2];
	double fVec1[2];
	double fRec23[2];
	FAUSTFLOAT fHbargraph0;
	FAUSTFLOAT fHbargraph1;
	double fConst23;
	
 public:
	FaustLA() {
	}
	
	FaustLA(const FaustLA&) = default;
	
	virtual ~FaustLA() = default;
	
	FaustLA& operator=(const FaustLA&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "Ali (simulation Claude)");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.9");
		m->declare("compile_options", "-a /tmp/tmp.TrPqW0L6N5 -lang cpp -fpga-mem-th 4 -ct 1 -cn FaustLA -scn FaustBase -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0");
		m->declare("filename", "la500a.dsp");
		m->declare("filters.lib/_tanhalf:author", "Julius O. Smith III");
		m->declare("filters.lib/_tanhalf:license", "MIT");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/svf:author", "Oleg Nesterov");
		m->declare("filters.lib/svf:copyright", "Copyright (C) 2020 Oleg Nesterov <oleg@redhat.com>");
		m->declare("filters.lib/svf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.13.6");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.5");
		m->declare("name", "LA500A");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.2");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.1");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.8.2");
	}

	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<double>(1.92e+05, std::max<double>(5e+01, static_cast<double>(fSampleRate)));
		fConst1 = std::tan(std::max<double>(0.0, std::min<double>(5.026548245743669 / fConst0, 1.5676547341413067)));
		fConst2 = std::min<double>(1.7976931348623157e+308, 1.0 / (fConst1 + 1.0));
		fConst3 = FaustLA_faustpower2_f(fConst2);
		fConst4 = std::tan(std::max<double>(0.0, std::min<double>(628.3185307179587 / fConst0, 1.5676547341413067)));
		fConst5 = fConst4 + 1.414213562373095;
		fConst6 = fConst4 * std::min<double>(1.7976931348623157e+308, 1.0 / (fConst4 * fConst5 + 1.0));
		fConst7 = 2.0 * fConst6;
		fConst8 = 2.0 * fConst4;
		fConst9 = std::tan(std::max<double>(0.0, std::min<double>(314.1592653589793 / fConst0, 1.5676547341413067)));
		fConst10 = fConst9 + 1.414213562373095;
		fConst11 = fConst9 * std::min<double>(1.7976931348623157e+308, 1.0 / (fConst9 * fConst10 + 1.0));
		fConst12 = 2.0 * fConst11;
		fConst13 = 2.0 * fConst9;
		fConst14 = std::exp(-(5e+01 / fConst0));
		fConst15 = std::exp(-(16.666666666666668 / fConst0));
		fConst16 = 1.0 / fConst0;
		fConst17 = 1.0 - std::exp(-(1.6666666666666667 / fConst0));
		fConst18 = std::exp(-(0.05 / fConst0));
		fConst19 = 1.0 - std::exp(-(0.2 / fConst0));
		fConst20 = 9.42477796076938 / fConst0;
		fConst21 = 2.0 * fConst1 * fConst2;
		fConst22 = std::exp(-(15.384615384615383 / fConst0));
		fConst23 = 0.07246376811594203 * fConst2;
	}
	
	virtual void instanceResetUserInterface() {
		fCheckbox0 = static_cast<FAUSTFLOAT>(0.0);
		fHslider0 = static_cast<FAUSTFLOAT>(1.0);
		fCheckbox1 = static_cast<FAUSTFLOAT>(0.0);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0);
		fHslider1 = static_cast<FAUSTFLOAT>(5.0);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0);
		fCheckbox2 = static_cast<FAUSTFLOAT>(0.0);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec6[l0] = 0.0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec7[l1] = 0.0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec8[l2] = 0.0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec9[l3] = 0.0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec10[l4] = 0.0;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec0[l5] = 0.0;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec1[l6] = 0.0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec2[l7] = 0.0;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec11[l8] = 0.0;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec12[l9] = 0.0;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec13[l10] = 0.0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec14[l11] = 0.0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec15[l12] = 0.0;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec3[l13] = 0.0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec4[l14] = 0.0;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec5[l15] = 0.0;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec16[l16] = 0.0;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec17[l17] = 0.0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec18[l18] = 0.0;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fVec0[l19] = 0.0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec19[l20] = 0.0;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec20[l21] = 0.0;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec21[l22] = 0.0;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec22[l23] = 0.0;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fVec1[l24] = 0.0;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec23[l25] = 0.0;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual FaustLA* clone() {
		return new FaustLA(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("LA500A");
		ui_interface->openHorizontalBox("Façade");
		ui_interface->declare(&fEntry0, "0", "");
		ui_interface->addNumEntry("Ratio", &fEntry0, FAUSTFLOAT(0.0), FAUSTFLOAT(0.0), FAUSTFLOAT(2.0), FAUSTFLOAT(1.0));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->addNumEntry("Filtre détection", &fEntry1, FAUSTFLOAT(0.0), FAUSTFLOAT(0.0), FAUSTFLOAT(2.0), FAUSTFLOAT(1.0));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Seuil", &fHslider1, FAUSTFLOAT(5.0), FAUSTFLOAT(0.0), FAUSTFLOAT(1e+01), FAUSTFLOAT(0.01));
		ui_interface->declare(&fCheckbox2, "3", "");
		ui_interface->addCheckButton("Attaque lente", &fCheckbox2);
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(1.0), FAUSTFLOAT(0.0), FAUSTFLOAT(1e+01), FAUSTFLOAT(0.01));
		ui_interface->declare(&fCheckbox1, "5", "");
		ui_interface->addCheckButton("Stéréo liée", &fCheckbox1);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Mètres");
		ui_interface->declare(&fHbargraph1, "unit", "dB");
		ui_interface->addHorizontalBargraph("Réduction", &fHbargraph1, FAUSTFLOAT(0.0), FAUSTFLOAT(4e+01));
		ui_interface->addHorizontalBargraph("VU sortie", &fHbargraph0, FAUSTFLOAT(-6e+01), FAUSTFLOAT(1e+01));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Réglages internes");
		ui_interface->declare(&fCheckbox0, "0", "");
		ui_interface->addCheckButton("Transfo de sortie", &fCheckbox0);
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		int iSlow0 = static_cast<int>(static_cast<double>(fCheckbox0));
		double fSlow1 = std::pow(1e+01, 0.15 * static_cast<double>(fHslider0));
		int iSlow2 = static_cast<int>(static_cast<double>(fCheckbox1));
		int iSlow3 = static_cast<int>(static_cast<double>(fEntry0));
		double fSlow4 = ((iSlow3 >= 2) ? 5.0 : ((iSlow3 >= 1) ? 1e+01 : 3.0)) + -1.0;
		double fSlow5 = 0.9128670038555998 / std::pow(1e+01, 0.05 * (2e+01 - 4.0 * static_cast<double>(fHslider1)));
		int iSlow6 = static_cast<int>(static_cast<double>(fEntry1));
		int iSlow7 = iSlow6 >= 2;
		int iSlow8 = iSlow6 >= 1;
		double fSlow9 = 1.0 - std::exp(-(fConst16 / ((static_cast<int>(static_cast<double>(fCheckbox2))) ? 0.1 : 0.025)));
		double fSlow10 = fConst16 * fSlow1;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			double fTemp0 = static_cast<double>(input0[i0]);
			double fTemp1 = 13.8 * fTemp0;
			double fTemp2 = fTemp1 - (fConst5 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst7 * fTemp2;
			double fTemp3 = fRec6[1] + fConst6 * fTemp2;
			fRec7[0] = fRec7[1] + fConst8 * fTemp3;
			double fTemp4 = fTemp1 - (fConst10 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fConst12 * fTemp4;
			double fTemp5 = fRec8[1] + fConst11 * fTemp4;
			fRec9[0] = fRec9[1] + fConst13 * fTemp5;
			double fTemp6 = std::max<double>(std::fabs(((iSlow7) ? fTemp1 - (fRec9[1] + fConst9 * fTemp5 + 1.414213562373095 * fTemp5) : ((iSlow8) ? fTemp1 - (fRec7[1] + fConst4 * fTemp3 + 1.414213562373095 * fTemp3) : fTemp1))), fConst14 * fRec10[1]);
			fRec10[0] = fTemp6;
			double fTemp7 = std::max<double>(fRec0[1], fRec1[1]);
			double fTemp8 = std::max<double>(fRec3[1], fRec4[1]);
			double fTemp9 = std::max<double>(fTemp7, fTemp8);
			double fTemp10 = ((iSlow2) ? fTemp9 : fTemp7);
			double fTemp11 = 1.0 + fTemp10;
			double fTemp12 = std::log10(fTemp11);
			double fTemp13 = 2e+01 * (std::log10(fSlow5 * std::max<double>(fTemp6, 1e-09)) - fTemp12);
			double fTemp14 = std::min<double>(fSlow4 * ((fTemp13 > 3.0) ? fTemp13 : ((fTemp13 > -3.0) ? 0.08333333333333333 * FaustLA_faustpower2_f(3.0 + fTemp13) : 0.0)), 4e+01);
			double fTemp15 = std::pow(1e+01, 0.05 * fTemp14);
			double fTemp16 = 2e+01 * std::log10(1.0 + fRec0[1]);
			double fTemp17 = (((-1.0 + fTemp15) > fRec0[1]) ? -1.0 + std::pow(1e+01, 0.05 * (fTemp16 + fSlow9 * (fTemp14 - fTemp16))) : -1.0 + fTemp15 + fConst15 * (1.0 - fTemp15 + fRec0[1]));
			fRec0[0] = fTemp17;
			double fTemp18 = 0.45 * fTemp17;
			fRec1[0] = ((fTemp18 > fRec1[1]) ? fRec1[1] + fConst17 * (fTemp18 - fRec1[1]) : fTemp18 + (fRec1[1] - fTemp18) * std::exp(-(fConst16 / (0.5 + 4.5 * fRec2[1]))));
			fRec2[0] = ((fTemp17 > 0.26) ? fRec2[1] + fConst19 * (1.0 - fRec2[1]) : fConst18 * fRec2[1]);
			double fTemp19 = static_cast<double>(input1[i0]);
			double fTemp20 = 13.8 * fTemp19;
			double fTemp21 = fTemp20 - (fConst5 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fConst7 * fTemp21;
			double fTemp22 = fRec11[1] + fConst6 * fTemp21;
			fRec12[0] = fRec12[1] + fConst8 * fTemp22;
			double fTemp23 = fTemp20 - (fConst10 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fConst12 * fTemp23;
			double fTemp24 = fRec13[1] + fConst11 * fTemp23;
			fRec14[0] = fRec14[1] + fConst13 * fTemp24;
			double fTemp25 = std::max<double>(std::fabs(((iSlow7) ? fTemp20 - (fRec14[1] + fConst9 * fTemp24 + 1.414213562373095 * fTemp24) : ((iSlow8) ? fTemp20 - (fRec12[1] + fConst4 * fTemp22 + 1.414213562373095 * fTemp22) : fTemp20))), fConst14 * fRec15[1]);
			fRec15[0] = fTemp25;
			double fTemp26 = ((iSlow2) ? fTemp9 : fTemp8);
			double fTemp27 = 1.0 + fTemp26;
			double fTemp28 = std::log10(fTemp27);
			double fTemp29 = 2e+01 * (std::log10(fSlow5 * std::max<double>(fTemp25, 1e-09)) - fTemp28);
			double fTemp30 = std::min<double>(fSlow4 * ((fTemp29 > 3.0) ? fTemp29 : ((fTemp29 > -3.0) ? 0.08333333333333333 * FaustLA_faustpower2_f(3.0 + fTemp29) : 0.0)), 4e+01);
			double fTemp31 = std::pow(1e+01, 0.05 * fTemp30);
			double fTemp32 = 2e+01 * std::log10(1.0 + fRec3[1]);
			double fTemp33 = (((-1.0 + fTemp31) > fRec3[1]) ? -1.0 + std::pow(1e+01, 0.05 * (fTemp32 + fSlow9 * (fTemp30 - fTemp32))) : -1.0 + fTemp31 + fConst15 * (1.0 - fTemp31 + fRec3[1]));
			fRec3[0] = fTemp33;
			double fTemp34 = 0.45 * fTemp33;
			fRec4[0] = ((fTemp34 > fRec4[1]) ? fRec4[1] + fConst17 * (fTemp34 - fRec4[1]) : fTemp34 + (fRec4[1] - fTemp34) * std::exp(-(fConst16 / (0.5 + 4.5 * fRec5[1]))));
			fRec5[0] = ((fTemp33 > 0.26) ? fRec5[1] + fConst19 * (1.0 - fRec5[1]) : fConst18 * fRec5[1]);
			double fTemp35 = fTemp0 * (13.8 + 0.7236720000000001 * (fTemp0 * fTemp10 / FaustLA_faustpower2_f(fTemp11)));
			double fTemp36 = fTemp35 / (fTemp11 * std::pow(1.0 + FaustLA_faustpower8_f(0.037037037037037035 * std::fabs(fSlow1 * (fTemp35 / fTemp11))), 0.125));
			double fTemp37 = fSlow1 * fTemp36;
			double fTemp38 = fRec16[1] + fSlow10 * fTemp36;
			double fTemp39 = FaustLA_faustpower4_f(8.333333333333334 * fTemp38);
			double fTemp40 = 1.0 + 5.0 * fTemp39;
			double fTemp41 = (fRec16[1] + fConst16 * (fTemp37 - 9.42477796076938 * (fTemp38 + fTemp38 * (fTemp39 - fTemp40) + fRec17[1]))) / (1.0 + fConst20 * fTemp40);
			fRec16[0] = fTemp41;
			double fTemp42 = fTemp41 - fRec16[1];
			fRec17[0] = std::max<double>(-0.006, std::min<double>(0.006, fRec17[1] + 0.1 * fTemp42 * (1.0 - 166.66666666666666 * fRec17[1] * static_cast<double>((fTemp42 > 0.0) - (fTemp42 < 0.0)))));
			double fTemp43 = ((iSlow0) ? fConst0 * fTemp42 : fTemp37) - fRec18[1];
			fRec18[0] = fRec18[1] + fConst21 * fTemp43;
			double fTemp44 = FaustLA_faustpower2_f(fTemp43);
			fVec0[0] = fTemp44;
			fRec19[0] = fConst22 * (fRec19[1] + std::min<double>(1.7976931348623157e+308, -(fConst3 * (fTemp44 - fVec0[1]))));
			double fTemp45 = fTemp19 * (13.8 + 0.7236720000000001 * (fTemp19 * fTemp26 / FaustLA_faustpower2_f(fTemp27)));
			double fTemp46 = fTemp45 / (fTemp27 * std::pow(1.0 + FaustLA_faustpower8_f(0.037037037037037035 * std::fabs(fSlow1 * (fTemp45 / fTemp27))), 0.125));
			double fTemp47 = fSlow1 * fTemp46;
			double fTemp48 = fRec20[1] + fSlow10 * fTemp46;
			double fTemp49 = FaustLA_faustpower4_f(8.333333333333334 * fTemp48);
			double fTemp50 = 1.0 + 5.0 * fTemp49;
			double fTemp51 = (fRec20[1] + fConst16 * (fTemp47 - 9.42477796076938 * (fTemp48 + fTemp48 * (fTemp49 - fTemp50) + fRec21[1]))) / (1.0 + fConst20 * fTemp50);
			fRec20[0] = fTemp51;
			double fTemp52 = fTemp51 - fRec20[1];
			fRec21[0] = std::max<double>(-0.006, std::min<double>(0.006, fRec21[1] + 0.1 * fTemp52 * (1.0 - 166.66666666666666 * fRec21[1] * static_cast<double>((fTemp52 > 0.0) - (fTemp52 < 0.0)))));
			double fTemp53 = ((iSlow0) ? fConst0 * fTemp52 : fTemp47) - fRec22[1];
			fRec22[0] = fRec22[1] + fConst21 * fTemp53;
			double fTemp54 = FaustLA_faustpower2_f(fTemp53);
			fVec1[0] = fTemp54;
			fRec23[0] = fConst22 * (fRec23[1] + std::min<double>(1.7976931348623157e+308, -(fConst3 * (fTemp54 - fVec1[1]))));
			fHbargraph0 = static_cast<FAUSTFLOAT>(std::max<double>(2e+01 * std::log10(std::max<double>(2.2250738585072014e-308, 0.8143322475570033 * std::max<double>(1e-06, std::sqrt(fConst3 * fTemp44 + fRec19[0])))), 2e+01 * std::log10(std::max<double>(2.2250738585072014e-308, 0.8143322475570033 * std::max<double>(1e-06, std::sqrt(fConst3 * fTemp54 + fRec23[0]))))));
			fHbargraph1 = static_cast<FAUSTFLOAT>(std::max<double>(2e+01 * fTemp12, 2e+01 * fTemp28));
			output0[i0] = static_cast<FAUSTFLOAT>(fConst23 * fTemp43);
			output1[i0] = static_cast<FAUSTFLOAT>(fConst23 * fTemp53);
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fVec0[1] = fVec0[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fVec1[1] = fVec1[0];
			fRec23[1] = fRec23[0];
		}
	}

};

#endif
