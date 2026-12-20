/* ------------------------------------------------------------
author: "Ali (simulation Claude)"
name: "LA500A"
Code generated with Faust 2.94.1 (https://faust.grame.fr)
Compilation options: -a /tmp/tmp.AwztRSYjRc -lang cpp -fpga-mem-th 4 -ct 1 -cn FaustLA -scn FaustBase -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0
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
static double FaustLA_faustpower3_f(double value_f) {
	return value_f * value_f * value_f;
}

class FaustLA : public FaustBase {
	
 private:
	
	int fSampleRate;
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	double fConst4;
	double fConst5;
	FAUSTFLOAT fCheckbox0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fCheckbox1;
	FAUSTFLOAT fCheckbox2;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fEntry1;
	double fConst6;
	double fConst7;
	double fConst8;
	double fRec6[2];
	double fConst9;
	double fConst10;
	double fConst11;
	double fRec7[2];
	double fConst12;
	double fConst13;
	double fRec8[2];
	double fConst14;
	double fConst15;
	double fRec0[2];
	double fConst16;
	double fConst17;
	double fRec1[2];
	double fConst18;
	double fRec2[2];
	double fRec9[2];
	double fRec10[2];
	double fRec11[2];
	double fRec3[2];
	double fRec4[2];
	double fRec5[2];
	double fConst19;
	double fConst20;
	double fConst21;
	double fRec12[2];
	double fConst22;
	double fConst23;
	double fConst24;
	double fConst25;
	double fRec13[2];
	double fConst26;
	double fRec14[2];
	double fConst27;
	double fConst28;
	double fConst29;
	double fRec15[2];
	double fRec16[2];
	double fConst30;
	double fRec17[2];
	double fConst31;
	double fConst32;
	double fRec18[2];
	double fConst33;
	double fRec19[2];
	double fConst34;
	double fConst35;
	double fConst36;
	double fRec20[2];
	double fVec0[2];
	double fConst37;
	double fRec21[2];
	double fRec22[2];
	double fRec23[2];
	double fRec24[2];
	double fRec25[2];
	double fRec26[2];
	double fRec27[2];
	double fRec28[2];
	double fRec29[2];
	double fRec30[2];
	double fVec1[2];
	double fRec31[2];
	FAUSTFLOAT fHbargraph0;
	FAUSTFLOAT fHbargraph1;
	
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
		m->declare("compile_options", "-a /tmp/tmp.AwztRSYjRc -lang cpp -fpga-mem-th 4 -ct 1 -cn FaustLA -scn FaustBase -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0");
		m->declare("filename", "la500a.dsp");
		m->declare("filters.lib/_tanhalf:author", "Julius O. Smith III");
		m->declare("filters.lib/_tanhalf:license", "MIT");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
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
		fConst1 = std::tan(std::max<double>(0.0, std::min<double>(58.433623356770156 / fConst0, 1.5676547341413067)));
		fConst2 = std::min<double>(1.7976931348623157e+308, 1.0 / (fConst1 + 1.0));
		fConst3 = std::tan(std::max<double>(0.0, std::min<double>(5.026548245743669 / fConst0, 1.5676547341413067)));
		fConst4 = std::min<double>(1.7976931348623157e+308, 1.0 / (fConst3 + 1.0));
		fConst5 = 0.07246376811594203 * fConst4;
		fConst6 = std::tan(std::max<double>(0.0, std::min<double>(691.1503837897545 / fConst0, 1.5676547341413067)));
		fConst7 = std::min<double>(1.7976931348623157e+308, 1.0 / (fConst6 + 1.0));
		fConst8 = 2.0 * fConst6 * fConst7;
		fConst9 = std::tan(std::max<double>(0.0, std::min<double>(314.1592653589793 / fConst0, 1.5676547341413067)));
		fConst10 = std::min<double>(1.7976931348623157e+308, 1.0 / (fConst9 + 1.0));
		fConst11 = 2.0 * fConst9 * fConst10;
		fConst12 = std::exp(-(2e+01 / fConst0));
		fConst13 = 1.0 - std::exp(-(5e+02 / fConst0));
		fConst14 = 18.37897445322551 / fConst0;
		fConst15 = 0.8888888888888888 / fConst0;
		fConst16 = 51.70630816959669 / fConst0;
		fConst17 = 1.0 - std::exp(-(0.23228803716608595 / fConst0));
		fConst18 = 3.5260930888575457 / fConst0;
		fConst19 = std::tan(std::max<double>(0.0, std::min<double>(219.9114857512855 / fConst0, 1.5676547341413067)));
		fConst20 = fConst19 * std::min<double>(1.7976931348623157e+308, 1.0 / (fConst19 + 1.0));
		fConst21 = 2.0 * fConst20;
		fConst22 = std::tan(std::max<double>(0.0, std::min<double>(94.24777960769379 / fConst0, 1.5676547341413067)));
		fConst23 = fConst22 + 1.414213562373095;
		fConst24 = fConst22 * std::min<double>(1.7976931348623157e+308, 1.0 / (fConst22 * fConst23 + 1.0));
		fConst25 = 2.0 * fConst24;
		fConst26 = 2.0 * fConst22;
		fConst27 = 1.0 / fConst0;
		fConst28 = 13.8 / fConst0;
		fConst29 = 9.42477796076938 / fConst0;
		fConst30 = 2.0 * fConst3 * fConst4;
		fConst31 = fConst22 * std::min<double>(1.7976931348623157e+308, 1.0 / (fConst22 + 1.0));
		fConst32 = 2.0 * fConst31;
		fConst33 = 2.0 * fConst1 * fConst2;
		fConst34 = std::tan(std::max<double>(0.0, std::min<double>(486.94686130641793 / fConst0, 1.5676547341413067)));
		fConst35 = fConst34 * std::min<double>(1.7976931348623157e+308, 1.0 / (fConst34 + 1.0));
		fConst36 = 2.0 * fConst35;
		fConst37 = std::exp(-(15.384615384615383 / fConst0));
	}
	
	virtual void instanceResetUserInterface() {
		fCheckbox0 = static_cast<FAUSTFLOAT>(0.0);
		fHslider0 = static_cast<FAUSTFLOAT>(1.0);
		fCheckbox1 = static_cast<FAUSTFLOAT>(0.0);
		fCheckbox2 = static_cast<FAUSTFLOAT>(0.0);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0);
		fHslider1 = static_cast<FAUSTFLOAT>(5.0);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0);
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
			fRec0[l3] = 0.0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec1[l4] = 0.0;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec2[l5] = 0.0;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec9[l6] = 0.0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec10[l7] = 0.0;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec11[l8] = 0.0;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec3[l9] = 0.0;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec4[l10] = 0.0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec5[l11] = 0.0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec12[l12] = 0.0;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec13[l13] = 0.0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec14[l14] = 0.0;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec15[l15] = 0.0;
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
			fRec19[l19] = 0.0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec20[l20] = 0.0;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fVec0[l21] = 0.0;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec21[l22] = 0.0;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec22[l23] = 0.0;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec23[l24] = 0.0;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec24[l25] = 0.0;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec25[l26] = 0.0;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec26[l27] = 0.0;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec27[l28] = 0.0;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec28[l29] = 0.0;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec29[l30] = 0.0;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec30[l31] = 0.0;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fVec1[l32] = 0.0;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec31[l33] = 0.0;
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
		double fSlow2 = 13.8 * fSlow1;
		int iSlow3 = static_cast<int>(static_cast<double>(fCheckbox1));
		int iSlow4 = static_cast<int>(static_cast<double>(fCheckbox2));
		int iSlow5 = static_cast<int>(static_cast<double>(fEntry0));
		int iSlow6 = iSlow5 >= 2;
		int iSlow7 = iSlow5 >= 1;
		double fSlow8 = ((iSlow6) ? 5.3 : ((iSlow7) ? 7.7 : 2.4));
		double fSlow9 = ((iSlow4) ? 0.581 * (fSlow8 + -1.0) + 1.0 : fSlow8) + -1.0;
		double fSlow10 = 0.9128670038555998 / std::pow(1e+01, 0.05 * (((iSlow6) ? 0.0 : ((iSlow7) ? -0.58 : 4.49)) + ((iSlow4) ? -6.88 : 0.0) + (15.53 - 4.0 * static_cast<double>(fHslider1))));
		int iSlow11 = static_cast<int>(static_cast<double>(fEntry1));
		int iSlow12 = iSlow11 >= 2;
		int iSlow13 = iSlow11 >= 1;
		double fSlow14 = ((iSlow4) ? 0.6156 : 1.0);
		double fSlow15 = 1.0 - std::exp(-(fConst14 / fSlow14));
		double fSlow16 = fConst15 / ((iSlow4) ? 0.7137 : 1.0);
		double fSlow17 = ((iSlow4) ? 0.9066 : 1.0);
		double fSlow18 = 1.2161 * fSlow17;
		double fSlow19 = 1.0 - std::exp(-(fConst16 / fSlow14));
		double fSlow20 = 0.6317 * fSlow17;
		double fSlow21 = 1.0 - std::exp(-(fConst18 / fSlow14));
		double fSlow22 = ((iSlow4) ? 0.28 : 0.55);
		double fSlow23 = fConst28 * fSlow1;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			double fTemp0 = static_cast<double>(input0[i0]);
			double fTemp1 = 13.8 * fTemp0;
			double fTemp2 = fTemp1 - fRec6[1];
			fRec6[0] = fRec6[1] + fConst8 * fTemp2;
			double fTemp3 = fTemp1 - fRec7[1];
			fRec7[0] = fRec7[1] + fConst11 * fTemp3;
			double fTemp4 = std::fabs(((iSlow12) ? fConst10 * fTemp3 : ((iSlow13) ? fConst7 * fTemp2 : fTemp1)));
			double fTemp5 = fConst12 * fRec8[1];
			double fTemp6 = ((fTemp4 > fRec8[1]) ? fRec8[1] + fConst13 * (fTemp4 - fRec8[1]) : fTemp5);
			fRec8[0] = fTemp6;
			double fTemp7 = std::max<double>(std::max<double>(fRec0[1], fRec1[1]), fRec2[1]);
			double fTemp8 = std::max<double>(std::max<double>(fRec3[1], fRec4[1]), fRec5[1]);
			double fTemp9 = std::max<double>(fTemp7, fTemp8);
			double fTemp10 = ((iSlow3) ? fTemp9 : fTemp7);
			double fTemp11 = std::log10(1.0 + fTemp10);
			double fTemp12 = 2e+01 * (std::log10(fSlow10 * std::max<double>(fTemp6, 1e-09)) - fTemp11);
			double fTemp13 = std::min<double>(fSlow9 * ((fTemp12 > 0.5) ? fTemp12 : ((fTemp12 > -0.5) ? 0.5 * FaustLA_faustpower2_f(0.5 + fTemp12) : 0.0)), 4e+01);
			double fTemp14 = std::pow(1e+01, 0.05 * fTemp13);
			double fTemp15 = 2e+01 * std::log10(1.0 + fRec0[1]);
			double fTemp16 = fTemp13 - fTemp15;
			double fTemp17 = (((-1.0 + fTemp14) > fRec0[1]) ? -1.0 + std::pow(1e+01, 0.05 * (fTemp15 + fTemp16 * (1.0 - std::exp(-(fSlow16 * (1.0 + 0.0337 * FaustLA_faustpower2_f(fTemp16))))))) : fRec0[1] + fSlow15 * (-1.0 - fRec0[1] + fTemp14));
			fRec0[0] = fTemp17;
			double fTemp18 = fSlow18 * fTemp17;
			double fTemp19 = fTemp18 - fRec1[1];
			fRec1[0] = ((fTemp18 > fRec1[1]) ? fRec1[1] + fConst17 * fTemp19 : fRec1[1] + fSlow19 * fTemp19);
			double fTemp20 = fSlow20 * fTemp17;
			double fTemp21 = fTemp20 - fRec2[1];
			fRec2[0] = ((fTemp20 > fRec2[1]) ? fRec2[1] + fConst17 * fTemp21 : fRec2[1] + fSlow21 * fTemp21);
			double fTemp22 = static_cast<double>(input1[i0]);
			double fTemp23 = 13.8 * fTemp22;
			double fTemp24 = fTemp23 - fRec9[1];
			fRec9[0] = fRec9[1] + fConst8 * fTemp24;
			double fTemp25 = fTemp23 - fRec10[1];
			fRec10[0] = fRec10[1] + fConst11 * fTemp25;
			double fTemp26 = std::fabs(((iSlow12) ? fConst10 * fTemp25 : ((iSlow13) ? fConst7 * fTemp24 : fTemp23)));
			double fTemp27 = fConst12 * fRec11[1];
			double fTemp28 = ((fTemp26 > fRec11[1]) ? fRec11[1] + fConst13 * (fTemp26 - fRec11[1]) : fTemp27);
			fRec11[0] = fTemp28;
			double fTemp29 = ((iSlow3) ? fTemp9 : fTemp8);
			double fTemp30 = std::log10(1.0 + fTemp29);
			double fTemp31 = 2e+01 * (std::log10(fSlow10 * std::max<double>(fTemp28, 1e-09)) - fTemp30);
			double fTemp32 = std::min<double>(fSlow9 * ((fTemp31 > 0.5) ? fTemp31 : ((fTemp31 > -0.5) ? 0.5 * FaustLA_faustpower2_f(0.5 + fTemp31) : 0.0)), 4e+01);
			double fTemp33 = std::pow(1e+01, 0.05 * fTemp32);
			double fTemp34 = 2e+01 * std::log10(1.0 + fRec3[1]);
			double fTemp35 = fTemp32 - fTemp34;
			double fTemp36 = (((-1.0 + fTemp33) > fRec3[1]) ? -1.0 + std::pow(1e+01, 0.05 * (fTemp34 + fTemp35 * (1.0 - std::exp(-(fSlow16 * (1.0 + 0.0337 * FaustLA_faustpower2_f(fTemp35))))))) : fRec3[1] + fSlow15 * (-1.0 - fRec3[1] + fTemp33));
			fRec3[0] = fTemp36;
			double fTemp37 = fSlow18 * fTemp36;
			double fTemp38 = fTemp37 - fRec4[1];
			fRec4[0] = ((fTemp37 > fRec4[1]) ? fRec4[1] + fConst17 * fTemp38 : fRec4[1] + fSlow19 * fTemp38);
			double fTemp39 = fSlow20 * fTemp36;
			double fTemp40 = fTemp39 - fRec5[1];
			fRec5[0] = ((fTemp39 > fRec5[1]) ? fRec5[1] + fConst17 * fTemp40 : fRec5[1] + fSlow21 * fTemp40);
			double fTemp41 = std::fabs(fTemp1);
			double fTemp42 = ((iSlow4) ? 2.0 * std::max<double>(fTemp1, 0.0) : fTemp41) - fRec12[1];
			fRec12[0] = fRec12[1] + fConst21 * fTemp42;
			double fTemp43 = fRec12[1] + fConst20 * fTemp42;
			double fTemp44 = fTemp43 - (fConst23 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fConst25 * fTemp44;
			double fTemp45 = fRec13[1] + fConst24 * fTemp44;
			fRec14[0] = fRec14[1] + fConst26 * fTemp45;
			double fTemp46 = 1.0 + fTemp10 * std::max<double>(0.3, 1.0 + fSlow22 * ((fTemp43 - (fRec14[1] + fConst22 * fTemp45 + 1.414213562373095 * fTemp45)) / (1e-06 + std::max<double>(fTemp41, fTemp5))));
			double fTemp47 = fTemp0 / (fTemp46 * std::pow(1.0 + FaustLA_faustpower8_f(0.037037037037037035 * std::fabs(fSlow2 * (fTemp0 / fTemp46))), 0.125));
			double fTemp48 = fSlow2 * fTemp47;
			double fTemp49 = fRec15[1] + fSlow23 * fTemp47;
			double fTemp50 = FaustLA_faustpower4_f(8.333333333333334 * fTemp49);
			double fTemp51 = 1.0 + 5.0 * fTemp50;
			double fTemp52 = (fRec15[1] + fConst27 * (fTemp48 - 9.42477796076938 * (fTemp49 + fTemp49 * (fTemp50 - fTemp51) + fRec16[1]))) / (1.0 + fConst29 * fTemp51);
			fRec15[0] = fTemp52;
			double fTemp53 = fTemp52 - fRec15[1];
			fRec16[0] = std::max<double>(-0.006, std::min<double>(0.006, fRec16[1] + 0.1 * fTemp53 * (1.0 - 166.66666666666666 * fRec16[1] * static_cast<double>((fTemp53 > 0.0) - (fTemp53 < 0.0)))));
			double fTemp54 = ((iSlow0) ? fConst0 * fTemp53 : fTemp48) - fRec17[1];
			fRec17[0] = fRec17[1] + fConst30 * fTemp54;
			double fTemp55 = fConst5 * fTemp54;
			double fTemp56 = fTemp55 - fRec18[1];
			fRec18[0] = fRec18[1] + fConst32 * fTemp56;
			double fTemp57 = fRec18[1] + fConst31 * fTemp56;
			double fTemp58 = fTemp55 + 0.0948 * (FaustLA_faustpower3_f(fTemp57) / (0.00045795999999999993 + FaustLA_faustpower2_f(fTemp57))) - fRec19[1];
			fRec19[0] = fRec19[1] + fConst33 * fTemp58;
			double fTemp59 = fConst2 * fTemp58;
			double fTemp60 = fTemp59 - fRec20[1];
			fRec20[0] = fRec20[1] + fConst36 * fTemp60;
			double fTemp61 = fTemp59 - 0.0435 * (fRec20[1] + fConst35 * fTemp60);
			double fTemp62 = FaustLA_faustpower2_f(fTemp61);
			fVec0[0] = fTemp62;
			fRec21[0] = fConst37 * (fRec21[1] + std::min<double>(1.7976931348623157e+308, -(190.44000000000003 * (fTemp62 - fVec0[1]))));
			double fTemp63 = std::fabs(fTemp23);
			double fTemp64 = ((iSlow4) ? 2.0 * std::max<double>(fTemp23, 0.0) : fTemp63) - fRec22[1];
			fRec22[0] = fRec22[1] + fConst21 * fTemp64;
			double fTemp65 = fRec22[1] + fConst20 * fTemp64;
			double fTemp66 = fTemp65 - (fConst23 * fRec23[1] + fRec24[1]);
			fRec23[0] = fRec23[1] + fConst25 * fTemp66;
			double fTemp67 = fRec23[1] + fConst24 * fTemp66;
			fRec24[0] = fRec24[1] + fConst26 * fTemp67;
			double fTemp68 = 1.0 + fTemp29 * std::max<double>(0.3, 1.0 + fSlow22 * ((fTemp65 - (fRec24[1] + fConst22 * fTemp67 + 1.414213562373095 * fTemp67)) / (1e-06 + std::max<double>(fTemp63, fTemp27))));
			double fTemp69 = fTemp22 / (fTemp68 * std::pow(1.0 + FaustLA_faustpower8_f(0.037037037037037035 * std::fabs(fSlow2 * (fTemp22 / fTemp68))), 0.125));
			double fTemp70 = fSlow2 * fTemp69;
			double fTemp71 = fRec25[1] + fSlow23 * fTemp69;
			double fTemp72 = FaustLA_faustpower4_f(8.333333333333334 * fTemp71);
			double fTemp73 = 1.0 + 5.0 * fTemp72;
			double fTemp74 = (fRec25[1] + fConst27 * (fTemp70 - 9.42477796076938 * (fTemp71 + fTemp71 * (fTemp72 - fTemp73) + fRec26[1]))) / (1.0 + fConst29 * fTemp73);
			fRec25[0] = fTemp74;
			double fTemp75 = fTemp74 - fRec25[1];
			fRec26[0] = std::max<double>(-0.006, std::min<double>(0.006, fRec26[1] + 0.1 * fTemp75 * (1.0 - 166.66666666666666 * fRec26[1] * static_cast<double>((fTemp75 > 0.0) - (fTemp75 < 0.0)))));
			double fTemp76 = ((iSlow0) ? fConst0 * fTemp75 : fTemp70) - fRec27[1];
			fRec27[0] = fRec27[1] + fConst30 * fTemp76;
			double fTemp77 = fConst5 * fTemp76;
			double fTemp78 = fTemp77 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst32 * fTemp78;
			double fTemp79 = fRec28[1] + fConst31 * fTemp78;
			double fTemp80 = fTemp77 + 0.0948 * (FaustLA_faustpower3_f(fTemp79) / (0.00045795999999999993 + FaustLA_faustpower2_f(fTemp79))) - fRec29[1];
			fRec29[0] = fRec29[1] + fConst33 * fTemp80;
			double fTemp81 = fConst2 * fTemp80;
			double fTemp82 = fTemp81 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst36 * fTemp82;
			double fTemp83 = fTemp81 - 0.0435 * (fRec30[1] + fConst35 * fTemp82);
			double fTemp84 = FaustLA_faustpower2_f(fTemp83);
			fVec1[0] = fTemp84;
			fRec31[0] = fConst37 * (fRec31[1] + std::min<double>(1.7976931348623157e+308, -(190.44000000000003 * (fTemp84 - fVec1[1]))));
			fHbargraph0 = static_cast<FAUSTFLOAT>(std::max<double>(2e+01 * std::log10(std::max<double>(2.2250738585072014e-308, 0.8143322475570033 * std::max<double>(1e-06, std::sqrt(190.44000000000003 * fTemp62 + fRec21[0])))), 2e+01 * std::log10(std::max<double>(2.2250738585072014e-308, 0.8143322475570033 * std::max<double>(1e-06, std::sqrt(190.44000000000003 * fTemp84 + fRec31[0]))))));
			fHbargraph1 = static_cast<FAUSTFLOAT>(std::max<double>(2e+01 * fTemp11, 2e+01 * fTemp30));
			output0[i0] = static_cast<FAUSTFLOAT>(fTemp61);
			output1[i0] = static_cast<FAUSTFLOAT>(fTemp83);
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fVec0[1] = fVec0[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fVec1[1] = fVec1[0];
			fRec31[1] = fRec31[0];
		}
	}

};

#endif
