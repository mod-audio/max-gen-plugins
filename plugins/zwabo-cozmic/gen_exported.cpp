#include "gen_exported.h"

namespace gen_exported {

/****************************************************************************************
Copyright (c) 2023 Cycling '74

The code that Max generates automatically and that end users are capable of
exporting and using, and any associated documentation files (the “Software”)
is a work of authorship for which Cycling '74 is the author and owner for
copyright purposes.

This Software is dual-licensed either under the terms of the Cycling '74
License for Max-Generated Code for Export, or alternatively under the terms
of the General Public License (GPL) Version 3. You may use the Software
according to either of these licenses as it is most appropriate for your
project on a case-by-case basis (proprietary or not).

A) Cycling '74 License for Max-Generated Code for Export

A license is hereby granted, free of charge, to any person obtaining a copy
of the Software (“Licensee”) to use, copy, modify, merge, publish, and
distribute copies of the Software, and to permit persons to whom the Software
is furnished to do so, subject to the following conditions:

The Software is licensed to Licensee for all uses that do not include the sale,
sublicensing, or commercial distribution of software that incorporates this
source code. This means that the Licensee is free to use this software for
educational, research, and prototyping purposes, to create musical or other
creative works with software that incorporates this source code, or any other
use that does not constitute selling software that makes use of this source
code. Commercial distribution also includes the packaging of free software with
other paid software, hardware, or software-provided commercial services.

For entities with UNDER 200k USD in annual revenue or funding, a license is hereby
granted, free of charge, for the sale, sublicensing, or commercial distribution
of software that incorporates this source code, for as long as the entity's
annual revenue remains below 200k USD annual revenue or funding.

For entities with OVER 200k USD in annual revenue or funding interested in the
sale, sublicensing, or commercial distribution of software that incorporates
this source code, please send inquiries to licensing (at) cycling74.com.

The above copyright notice and this license shall be included in all copies or
substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

Please see
https://support.cycling74.com/hc/en-us/articles/360050779193-Gen-Code-Export-Licensing-FAQ
for additional information

B) General Public License Version 3 (GPLv3)
Details of the GPLv3 license can be found at: https://www.gnu.org/licenses/gpl-3.0.html
****************************************************************************************/

// global noise generator
Noise noise;
static const int GENLIB_LOOPCOUNT_BAIL = 100000;


// The State struct contains all the state and procedures for the gendsp kernel
typedef struct State {
	CommonState __commonstate;
	Change __m_change_103;
	Change __m_change_94;
	Data m_delay_60;
	Data m_delay_59;
	Data m_delay_58;
	Data m_delay_72;
	Data m_urn_53;
	Delay m_delay_55;
	Delay m_delay_46;
	Delta __m_delta_126;
	PlusEquals __m_pluseq_129;
	int __exception;
	int vectorsize;
	t_sample m_Filter_68;
	t_sample m_speed_67;
	t_sample m_crossfeed_56;
	t_sample m_feedback_69;
	t_sample m_double_71;
	t_sample m_Filter_On_70;
	t_sample m_RandSpeed_57;
	t_sample m_mix_66;
	t_sample m_count_52;
	t_sample m_clear_54;
	t_sample m_reset_61;
	t_sample m_REC_65;
	t_sample m_reverse_62;
	t_sample m_time_64;
	t_sample m_RandSpdOn_63;
	t_sample __m_count_73;
	t_sample __m_count_77;
	t_sample m_value_51;
	t_sample __m_count_138;
	t_sample __m_carry_134;
	t_sample __m_count_132;
	t_sample __m_latch_130;
	t_sample __m_carry_140;
	t_sample __m_latch_155;
	t_sample __m_latch_154;
	t_sample __m_latch_179;
	t_sample __m_latch_178;
	t_sample __m_carry_75;
	t_sample __m_latch_128;
	t_sample __m_latch_124;
	t_sample __m_count_90;
	t_sample __m_latch_87;
	t_sample __m_carry_79;
	t_sample __m_latch_127;
	t_sample __m_carry_92;
	t_sample __m_carry_101;
	t_sample __m_count_99;
	t_sample __m_latch_123;
	t_sample __m_latch_112;
	t_sample m_clear_50;
	t_sample m_history_49;
	t_sample m_count_48;
	t_sample m_history_15;
	t_sample m_history_16;
	t_sample m_history_14;
	t_sample m_history_13;
	t_sample m_history_12;
	t_sample m_history_17;
	t_sample m_history_19;
	t_sample m_history_18;
	t_sample m_history_21;
	t_sample m_history_20;
	t_sample m_history_22;
	t_sample m_history_11;
	t_sample m_history_9;
	t_sample m_history_2;
	t_sample m_history_3;
	t_sample m_history_1;
	t_sample samplerate;
	t_sample m_history_10;
	t_sample m_history_4;
	t_sample m_history_6;
	t_sample m_history_5;
	t_sample m_history_8;
	t_sample m_history_7;
	t_sample __m_latch_181;
	t_sample m_history_23;
	t_sample m_history_25;
	t_sample m_history_40;
	t_sample m_history_41;
	t_sample m_history_39;
	t_sample m_history_38;
	t_sample m_history_37;
	t_sample m_history_42;
	t_sample m_history_44;
	t_sample m_history_43;
	t_sample m_value_47;
	t_sample m_history_45;
	t_sample m_history_24;
	t_sample m_history_36;
	t_sample m_history_34;
	t_sample m_history_28;
	t_sample m_history_27;
	t_sample m_history_26;
	t_sample m_history_35;
	t_sample m_history_29;
	t_sample m_history_31;
	t_sample m_history_30;
	t_sample m_history_33;
	t_sample m_history_32;
	t_sample __m_latch_182;
	// re-initialize all member variables;
	inline void reset(t_param __sr, int __vs) {
		__exception = 0;
		vectorsize = __vs;
		samplerate = __sr;
		m_history_1 = ((int)0);
		m_history_2 = ((int)0);
		m_history_3 = ((int)0);
		m_history_4 = ((int)0);
		m_history_5 = ((int)0);
		m_history_6 = ((int)0);
		m_history_7 = ((int)0);
		m_history_8 = ((int)0);
		m_history_9 = ((int)0);
		m_history_10 = ((int)0);
		m_history_11 = ((int)0);
		m_history_12 = ((int)0);
		m_history_13 = ((int)0);
		m_history_14 = ((int)0);
		m_history_15 = ((int)0);
		m_history_16 = ((int)0);
		m_history_17 = ((int)0);
		m_history_18 = ((int)0);
		m_history_19 = ((int)0);
		m_history_20 = ((int)0);
		m_history_21 = ((int)0);
		m_history_22 = ((int)0);
		m_history_23 = ((int)0);
		m_history_24 = ((int)0);
		m_history_25 = ((int)0);
		m_history_26 = ((int)0);
		m_history_27 = ((int)0);
		m_history_28 = ((int)0);
		m_history_29 = ((int)0);
		m_history_30 = ((int)0);
		m_history_31 = ((int)0);
		m_history_32 = ((int)0);
		m_history_33 = ((int)0);
		m_history_34 = ((int)0);
		m_history_35 = ((int)0);
		m_history_36 = ((int)0);
		m_history_37 = ((int)0);
		m_history_38 = ((int)0);
		m_history_39 = ((int)0);
		m_history_40 = ((int)0);
		m_history_41 = ((int)0);
		m_history_42 = ((int)0);
		m_history_43 = ((int)0);
		m_history_44 = ((int)0);
		m_history_45 = ((int)0);
		m_delay_46.reset("m_delay_46", ((int)24000));
		m_value_47 = ((int)0);
		m_count_48 = ((int)0);
		m_history_49 = ((int)0);
		m_clear_50 = ((int)0);
		m_value_51 = ((int)0);
		m_count_52 = ((int)0);
		m_urn_53.reset("urn", ((int)1024), ((int)1));
		m_clear_54 = ((int)0);
		m_delay_55.reset("m_delay_55", ((int)20));
		m_crossfeed_56 = 0;
		m_RandSpeed_57 = 0.7;
		m_delay_58.reset("delay4", ((int)480000), ((int)1));
		m_delay_59.reset("delay2", ((int)480000), ((int)1));
		m_delay_60.reset("delay3", ((int)480000), ((int)1));
		m_reset_61 = 0;
		m_reverse_62 = 0;
		m_RandSpdOn_63 = 0;
		m_time_64 = 2500;
		m_REC_65 = 0;
		m_mix_66 = 0.5;
		m_speed_67 = 1;
		m_Filter_68 = 0;
		m_feedback_69 = 1;
		m_Filter_On_70 = 0;
		m_double_71 = 0;
		m_delay_72.reset("delay1", ((int)480000), ((int)1));
		__m_count_73 = 0;
		__m_carry_75 = 0;
		__m_count_77 = 0;
		__m_carry_79 = 0;
		__m_latch_87 = 0;
		__m_count_90 = 0;
		__m_carry_92 = 0;
		__m_change_94.reset(0);
		__m_count_99 = 0;
		__m_carry_101 = 0;
		__m_change_103.reset(0);
		__m_latch_112 = 0;
		__m_latch_123 = 0;
		__m_latch_124 = 0;
		__m_delta_126.reset(0);
		__m_latch_127 = 0;
		__m_latch_128 = 0;
		__m_pluseq_129.reset(0);
		__m_latch_130 = 0;
		__m_count_132 = 0;
		__m_carry_134 = 0;
		__m_count_138 = 0;
		__m_carry_140 = 0;
		__m_latch_154 = 0;
		__m_latch_155 = 0;
		__m_latch_178 = 0;
		__m_latch_179 = 0;
		__m_latch_181 = 0;
		__m_latch_182 = 0;
		genlib_reset_complete(this);
		
	};
	// the signal processing routine;
	inline int perform(t_sample ** __ins, t_sample ** __outs, int __n) {
		vectorsize = __n;
		const t_sample * __in1 = __ins[0];
		const t_sample * __in2 = __ins[1];
		t_sample * __out1 = __outs[0];
		t_sample * __out2 = __outs[1];
		if (__exception) {
			return __exception;
			
		} else if (( (__in1 == 0) || (__in2 == 0) || (__out1 == 0) || (__out2 == 0) )) {
			__exception = GENLIB_ERR_NULL_BUFFER;
			return __exception;
			
		};
		int delay3_dim = m_delay_60.dim;
		int delay3_channels = m_delay_60.channels;
		int dim_236 = delay3_dim;
		int delay4_dim = m_delay_58.dim;
		int delay4_channels = m_delay_58.channels;
		int dim_138 = delay4_dim;
		t_sample choice_81 = int(m_REC_65);
		t_sample crossfeed_126 = m_crossfeed_56;
		t_sample crossfeed_116 = crossfeed_126;
		int delay2_dim = m_delay_59.dim;
		int delay2_channels = m_delay_59.channels;
		int dim_336 = delay2_dim;
		int delay1_dim = m_delay_72.dim;
		int delay1_channels = m_delay_72.channels;
		int dim_434 = delay1_dim;
		t_sample choice_83 = int(m_REC_65);
		t_sample crossfeed_110 = crossfeed_126;
		t_sample mul_98 = (crossfeed_110 * ((t_sample)0.6));
		t_sample crossfeed_113 = crossfeed_126;
		t_sample mul_97 = (crossfeed_113 * ((t_sample)0.6));
		t_sample add_70 = (m_reset_61 + ((int)1));
		t_sample fdb_71 = add_70;
		t_sample add_2 = (m_RandSpdOn_63 + ((int)1));
		t_sample add_45 = (m_REC_65 + ((int)1));
		t_sample REC_46 = add_45;
		t_sample choice_85 = int(REC_46);
		t_sample selector_48 = ((choice_85 >= 2) ? m_feedback_69 : ((choice_85 >= 1) ? ((int)1) : 0));
		t_sample choice_86 = int(fdb_71);
		t_sample selector_73 = ((choice_86 >= 2) ? ((int)0) : ((choice_86 >= 1) ? selector_48 : 0));
		t_sample fdback_62 = selector_73;
		t_sample fdback_63 = fdback_62;
		t_sample fdback_60 = fdback_62;
		t_sample fdback_61 = fdback_62;
		t_sample filter_328 = m_Filter_68;
		t_sample filter_426 = filter_328;
		t_sample REC_47 = REC_46;
		t_sample add_443 = (m_Filter_On_70 + ((int)1));
		t_sample filterOn_129 = add_443;
		t_sample filterOn_327 = filterOn_129;
		t_sample filterOn_425 = filterOn_129;
		t_sample fdb_52 = fdb_71;
		int gte_452 = (m_speed_67 >= ((t_sample)1.9));
		int mul_451 = (gte_452 * ((int)3));
		int lt_450 = (m_speed_67 < ((t_sample)1.9));
		int mul_453 = (lt_450 * ((int)2));
		int lte_449 = (m_speed_67 <= ((t_sample)0.6));
		int mul_448 = (lte_449 * ((int)1));
		int gt_447 = (m_speed_67 > ((t_sample)0.6));
		int mul_446 = (gt_447 * ((int)2));
		__m_latch_87 = (((((gt_447 + lte_449) + lt_450) + gte_452) != 0) ? (((mul_453 + mul_446) + mul_448) + mul_451) : __m_latch_87);
		int latch_458 = __m_latch_87;
		int sub_445 = (latch_458 - ((int)2));
		int choice_88 = sub_445;
		t_sample selector_457 = ((choice_88 >= 3) ? ((int)2) : ((choice_88 >= 2) ? ((int)1) : ((choice_88 >= 1) ? ((t_sample)0.5) : 0)));
		t_sample gen_459 = selector_457;
		t_sample choice_89 = int(fdb_52);
		t_sample selector_54 = ((choice_89 >= 2) ? ((int)1) : ((choice_89 >= 1) ? gen_459 : 0));
		t_sample Potspeed_76 = selector_54;
		t_sample filterOn_227 = filterOn_129;
		t_sample filter_130 = filter_328;
		t_sample sub_1672 = (m_RandSpeed_57 - ((t_sample)0.1));
		t_sample scale_1669 = ((safepow((sub_1672 * ((t_sample)0.3448275862069)), ((int)2)) * ((int)3)) + ((int)0));
		t_sample scale_1 = scale_1669;
		int size = ((((int)3) <= ((int)1)) ? ((int)1) : ((((int)3) >= ((int)1024)) ? ((int)1024) : ((int)3)));
		int size_37 = ((((int)260) <= ((int)1)) ? ((int)1) : ((((int)260) >= ((int)1024)) ? ((int)1024) : ((int)260)));
		t_sample choice_109 = int(add_2);
		t_sample double_107 = m_double_71;
		t_sample double_104 = double_107;
		t_sample filter_228 = filter_328;
		t_sample fdb_67 = fdb_71;
		t_sample choice_110 = int(fdb_67);
		t_sample selector_69 = ((choice_110 >= 2) ? ((int)1) : ((choice_110 >= 1) ? m_reverse_62 : 0));
		t_sample add_96 = (selector_69 + ((int)1));
		t_sample choice_111 = int(REC_47);
		t_sample selector_49 = ((choice_111 >= 2) ? ((int)1) : ((choice_111 >= 1) ? add_96 : 0));
		t_sample reverse_132 = selector_49;
		t_sample reverse_330 = reverse_132;
		t_sample reverse_230 = reverse_132;
		t_sample reverse_428 = reverse_132;
		t_sample choice_113 = int(reverse_230);
		int min_122 = (-1);
		int lte_247 = (filter_228 <= ((int)0));
		int not_246 = (!lte_247);
		__m_latch_123 = ((not_246 != 0) ? filter_228 : __m_latch_123);
		t_sample latch_248 = __m_latch_123;
		t_sample sub_1680 = (latch_248 - ((int)0));
		t_sample scale_1677 = ((safepow((sub_1680 * ((t_sample)0.01)), ((int)1)) * ((int)995)) + ((int)5));
		t_sample scale_252 = scale_1677;
		int gte_250 = (filter_228 >= ((int)0));
		int not_249 = (!gte_250);
		__m_latch_124 = ((not_249 != 0) ? filter_228 : __m_latch_124);
		t_sample latch_251 = __m_latch_124;
		t_sample sub_1684 = (latch_251 - (-100));
		t_sample scale_1681 = ((safepow((sub_1684 * ((t_sample)0.01)), ((int)1)) * ((int)22500)) + ((int)500));
		t_sample scale_253 = scale_1681;
		t_sample min_290 = ((scale_253 < ((int)0)) ? ((int)0) : scale_253);
		t_sample omega = safediv((min_290 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn = sin(omega);
		t_sample cs = cos(omega);
		t_sample alpha = ((sn * ((t_sample)0.5)) * ((int)2));
		t_sample b0 = safediv(((int)1), (((int)1) + alpha));
		t_sample a2 = (((((int)1) - cs) * ((t_sample)0.5)) * b0);
		t_sample a1 = ((((int)1) - cs) * b0);
		t_sample b1 = ((((int)-2) * cs) * b0);
		t_sample b2 = ((((int)1) - alpha) * b0);
		t_sample expr_306 = a2;
		t_sample expr_307 = a1;
		t_sample expr_308 = a2;
		t_sample expr_309 = b1;
		t_sample expr_310 = b2;
		t_sample min_262 = ((scale_252 < ((int)0)) ? ((int)0) : scale_252);
		t_sample omega_315 = safediv((min_262 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn_318 = sin(omega_315);
		t_sample cs_320 = cos(omega_315);
		t_sample alpha_319 = ((sn_318 * ((t_sample)0.5)) * ((t_sample)2));
		t_sample b_312 = safediv(((int)1), (((int)1) + alpha_319));
		t_sample a_313 = (((((int)1) + cs_320) * ((t_sample)0.5)) * b_312);
		t_sample a_317 = ((-(((int)1) + cs_320)) * b_312);
		t_sample b_316 = ((((int)-2) * cs_320) * b_312);
		t_sample b_314 = ((((int)1) - alpha_319) * b_312);
		t_sample expr_278 = a_313;
		t_sample expr_279 = a_317;
		t_sample expr_280 = a_313;
		t_sample expr_281 = b_316;
		t_sample expr_282 = b_314;
		t_sample choice_125 = int(filterOn_227);
		t_sample choice_144 = int(reverse_428);
		int min_153 = (-1);
		int lte_461 = (filter_426 <= ((int)0));
		int not_460 = (!lte_461);
		__m_latch_154 = ((not_460 != 0) ? filter_426 : __m_latch_154);
		t_sample latch_462 = __m_latch_154;
		t_sample sub_1693 = (latch_462 - ((int)0));
		t_sample scale_1690 = ((safepow((sub_1693 * ((t_sample)0.01)), ((int)1)) * ((int)995)) + ((int)5));
		t_sample scale_466 = scale_1690;
		int gte_464 = (filter_426 >= ((int)0));
		int not_463 = (!gte_464);
		__m_latch_155 = ((not_463 != 0) ? filter_426 : __m_latch_155);
		t_sample latch_465 = __m_latch_155;
		t_sample sub_1697 = (latch_465 - (-100));
		t_sample scale_1694 = ((safepow((sub_1697 * ((t_sample)0.01)), ((int)1)) * ((int)22500)) + ((int)500));
		t_sample scale_467 = scale_1694;
		t_sample min_504 = ((scale_467 < ((int)0)) ? ((int)0) : scale_467);
		t_sample omega_545 = safediv((min_504 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn_552 = sin(omega_545);
		t_sample cs_551 = cos(omega_545);
		t_sample alpha_544 = ((sn_552 * ((t_sample)0.5)) * ((int)2));
		t_sample b_547 = safediv(((int)1), (((int)1) + alpha_544));
		t_sample a_548 = (((((int)1) - cs_551) * ((t_sample)0.5)) * b_547);
		t_sample a_550 = ((((int)1) - cs_551) * b_547);
		t_sample b_546 = ((((int)-2) * cs_551) * b_547);
		t_sample b_543 = ((((int)1) - alpha_544) * b_547);
		t_sample expr_520 = a_548;
		t_sample expr_521 = a_550;
		t_sample expr_522 = a_548;
		t_sample expr_523 = b_546;
		t_sample expr_524 = b_543;
		t_sample min_476 = ((scale_466 < ((int)0)) ? ((int)0) : scale_466);
		t_sample omega_529 = safediv((min_476 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn_532 = sin(omega_529);
		t_sample cs_528 = cos(omega_529);
		t_sample alpha_534 = ((sn_532 * ((t_sample)0.5)) * ((t_sample)2));
		t_sample b_526 = safediv(((int)1), (((int)1) + alpha_534));
		t_sample a_527 = (((((int)1) + cs_528) * ((t_sample)0.5)) * b_526);
		t_sample a_531 = ((-(((int)1) + cs_528)) * b_526);
		t_sample b_530 = ((((int)-2) * cs_528) * b_526);
		t_sample b_533 = ((((int)1) - alpha_534) * b_526);
		t_sample expr_492 = a_527;
		t_sample expr_493 = a_531;
		t_sample expr_494 = a_527;
		t_sample expr_495 = b_530;
		t_sample expr_496 = b_533;
		t_sample choice_156 = int(filterOn_425);
		int min_157 = (-1);
		t_sample choice_158 = int(reverse_330);
		int min_167 = (-1);
		t_sample choice_168 = int(reverse_132);
		int min_177 = (-1);
		int lte_149 = (filter_130 <= ((int)0));
		int not_148 = (!lte_149);
		__m_latch_178 = ((not_148 != 0) ? filter_130 : __m_latch_178);
		t_sample latch_150 = __m_latch_178;
		t_sample sub_1702 = (latch_150 - ((int)0));
		t_sample scale_1699 = ((safepow((sub_1702 * ((t_sample)0.01)), ((int)1)) * ((int)995)) + ((int)5));
		t_sample scale_154 = scale_1699;
		int gte_152 = (filter_130 >= ((int)0));
		int not_151 = (!gte_152);
		__m_latch_179 = ((not_151 != 0) ? filter_130 : __m_latch_179);
		t_sample latch_153 = __m_latch_179;
		t_sample sub_1706 = (latch_153 - (-100));
		t_sample scale_1703 = ((safepow((sub_1706 * ((t_sample)0.01)), ((int)1)) * ((int)22500)) + ((int)500));
		t_sample scale_155 = scale_1703;
		t_sample min_192 = ((scale_155 < ((int)0)) ? ((int)0) : scale_155);
		t_sample omega_555 = safediv((min_192 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn_562 = sin(omega_555);
		t_sample cs_561 = cos(omega_555);
		t_sample alpha_554 = ((sn_562 * ((t_sample)0.5)) * ((int)2));
		t_sample b_557 = safediv(((int)1), (((int)1) + alpha_554));
		t_sample a_558 = (((((int)1) - cs_561) * ((t_sample)0.5)) * b_557);
		t_sample a_559 = ((((int)1) - cs_561) * b_557);
		t_sample b_556 = ((((int)-2) * cs_561) * b_557);
		t_sample b_553 = ((((int)1) - alpha_554) * b_557);
		t_sample expr_208 = a_558;
		t_sample expr_209 = a_559;
		t_sample expr_210 = a_558;
		t_sample expr_211 = b_556;
		t_sample expr_212 = b_553;
		t_sample min_164 = ((scale_154 < ((int)0)) ? ((int)0) : scale_154);
		t_sample omega_217 = safediv((min_164 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn_220 = sin(omega_217);
		t_sample cs_221 = cos(omega_217);
		t_sample alpha_222 = ((sn_220 * ((t_sample)0.5)) * ((t_sample)2));
		t_sample b_214 = safediv(((int)1), (((int)1) + alpha_222));
		t_sample a_215 = (((((int)1) + cs_221) * ((t_sample)0.5)) * b_214);
		t_sample a_219 = ((-(((int)1) + cs_221)) * b_214);
		t_sample b_218 = ((((int)-2) * cs_221) * b_214);
		t_sample b_216 = ((((int)1) - alpha_222) * b_214);
		t_sample expr_180 = a_215;
		t_sample expr_181 = a_219;
		t_sample expr_182 = a_215;
		t_sample expr_183 = b_218;
		t_sample expr_184 = b_216;
		t_sample choice_180 = int(filterOn_129);
		int lte_347 = (filter_328 <= ((int)0));
		int not_346 = (!lte_347);
		__m_latch_181 = ((not_346 != 0) ? filter_328 : __m_latch_181);
		t_sample latch_348 = __m_latch_181;
		t_sample sub_1711 = (latch_348 - ((int)0));
		t_sample scale_1708 = ((safepow((sub_1711 * ((t_sample)0.01)), ((int)1)) * ((int)995)) + ((int)5));
		t_sample scale_352 = scale_1708;
		int gte_350 = (filter_328 >= ((int)0));
		int not_349 = (!gte_350);
		__m_latch_182 = ((not_349 != 0) ? filter_328 : __m_latch_182);
		t_sample latch_351 = __m_latch_182;
		t_sample sub_1715 = (latch_351 - (-100));
		t_sample scale_1712 = ((safepow((sub_1715 * ((t_sample)0.01)), ((int)1)) * ((int)22500)) + ((int)500));
		t_sample scale_353 = scale_1712;
		t_sample min_390 = ((scale_353 < ((int)0)) ? ((int)0) : scale_353);
		t_sample omega_565 = safediv((min_390 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn_569 = sin(omega_565);
		t_sample cs_572 = cos(omega_565);
		t_sample alpha_564 = ((sn_569 * ((t_sample)0.5)) * ((int)2));
		t_sample b_567 = safediv(((int)1), (((int)1) + alpha_564));
		t_sample a_570 = (((((int)1) - cs_572) * ((t_sample)0.5)) * b_567);
		t_sample a_568 = ((((int)1) - cs_572) * b_567);
		t_sample b_566 = ((((int)-2) * cs_572) * b_567);
		t_sample b_563 = ((((int)1) - alpha_564) * b_567);
		t_sample expr_406 = a_570;
		t_sample expr_407 = a_568;
		t_sample expr_408 = a_570;
		t_sample expr_409 = b_566;
		t_sample expr_410 = b_563;
		t_sample min_362 = ((scale_352 < ((int)0)) ? ((int)0) : scale_352);
		t_sample omega_414 = safediv((min_362 * ((t_sample)6.2831853071796)), samplerate);
		t_sample sn_417 = sin(omega_414);
		t_sample cs_420 = cos(omega_414);
		t_sample alpha_418 = ((sn_417 * ((t_sample)0.5)) * ((t_sample)2));
		t_sample b_412 = safediv(((int)1), (((int)1) + alpha_418));
		t_sample a_413 = (((((int)1) + cs_420) * ((t_sample)0.5)) * b_412);
		t_sample a_416 = ((-(((int)1) + cs_420)) * b_412);
		t_sample b_415 = ((((int)-2) * cs_420) * b_412);
		t_sample b_419 = ((((int)1) - alpha_418) * b_412);
		t_sample expr_378 = a_413;
		t_sample expr_379 = a_416;
		t_sample expr_380 = a_413;
		t_sample expr_381 = b_415;
		t_sample expr_382 = b_419;
		t_sample choice_183 = int(filterOn_327);
		int min_184 = (-1);
		// the main sample loop;
		while ((__n--)) {
			const t_sample in1 = (*(__in1++));
			const t_sample in2 = (*(__in2++));
			t_sample add_123 = (m_history_9 + m_history_2);
			__m_count_73 = (((int)0) ? 0 : (fixdenorm(__m_count_73 + ((int)1))));
			int carry_74 = 0;
			if ((((int)0) != 0)) {
				__m_count_73 = 0;
				__m_carry_75 = 0;
				
			} else if (((dim_236 > 0) && (__m_count_73 >= dim_236))) {
				int wraps_76 = (__m_count_73 / dim_236);
				__m_carry_75 = (__m_carry_75 + wraps_76);
				__m_count_73 = (__m_count_73 - (wraps_76 * dim_236));
				carry_74 = 1;
				
			};
			int counter_237 = __m_count_73;
			int counter_238 = carry_74;
			int counter_239 = __m_carry_75;
			t_sample add_122 = (m_history_11 + m_history_8);
			__m_count_77 = (((int)0) ? 0 : (fixdenorm(__m_count_77 + ((int)1))));
			int carry_78 = 0;
			if ((((int)0) != 0)) {
				__m_count_77 = 0;
				__m_carry_79 = 0;
				
			} else if (((dim_138 > 0) && (__m_count_77 >= dim_138))) {
				int wraps_80 = (__m_count_77 / dim_138);
				__m_carry_79 = (__m_carry_79 + wraps_80);
				__m_count_77 = (__m_count_77 - (wraps_80 * dim_138));
				carry_78 = 1;
				
			};
			int counter_139 = __m_count_77;
			int counter_140 = carry_78;
			int counter_141 = __m_carry_79;
			t_sample selector_542 = ((choice_81 >= 1) ? in2 : 0);
			t_sample add_145 = (selector_542 + add_122);
			bool index_ignore_82 = ((counter_139 >= delay4_dim) || (counter_139 < 0));
			if ((!index_ignore_82)) {
				m_delay_58.write(add_145, counter_139, 0);
				
			};
			t_sample add_124 = (m_history_12 + m_history_5);
			t_sample add_343 = (selector_542 + add_124);
			t_sample add_125 = (m_history_10 + m_history_4);
			t_sample selector_541 = ((choice_83 >= 1) ? in1 : 0);
			t_sample add_243 = (selector_541 + add_123);
			bool index_ignore_84 = ((counter_237 >= delay3_dim) || (counter_237 < 0));
			if ((!index_ignore_84)) {
				m_delay_60.write(add_243, counter_237, 0);
				
			};
			t_sample add_441 = (selector_541 + add_125);
			t_sample tap_59 = m_delay_55.read_step(((int)20));
			__m_count_90 = (((int)0) ? 0 : (fixdenorm(__m_count_90 + m_history_49)));
			int carry_91 = 0;
			if ((((int)0) != 0)) {
				__m_count_90 = 0;
				__m_carry_92 = 0;
				
			} else if (((((int)48000) > 0) && (__m_count_90 >= ((int)48000)))) {
				int wraps_93 = (__m_count_90 / ((int)48000));
				__m_carry_92 = (__m_carry_92 + wraps_93);
				__m_count_90 = (__m_count_90 - (wraps_93 * ((int)48000)));
				carry_91 = 1;
				
			};
			t_sample counter_24 = __m_count_90;
			int counter_25 = carry_91;
			int counter_26 = __m_carry_92;
			if ((((m_count_52 == ((int)0)) || __m_change_94(size)) || m_clear_54)) {
				m_count_52 = size;
				m_clear_54 = ((int)0);
				
			};
			if (counter_25) {
				t_sample r = floor((fabs(noise()) * m_count_52));
				int urn_dim = m_urn_53.dim;
				int urn_channels = m_urn_53.channels;
				int index_trunc_95 = fixnan(floor(r));
				bool index_ignore_96 = ((index_trunc_95 >= urn_dim) || (index_trunc_95 < 0));
				// samples urn channel 1;
				m_value_51 = (index_ignore_96 ? 0 : m_urn_53.read(index_trunc_95, 0));
				m_count_52 = (m_count_52 - ((int)1));
				int index_trunc_97 = fixnan(floor(r));
				bool index_ignore_98 = ((index_trunc_97 >= urn_dim) || (index_trunc_97 < 0));
				if ((!index_ignore_98)) {
					m_urn_53.write(m_count_52, index_trunc_97, 0);
					
				};
				
			};
			t_sample expr_30 = m_value_51;
			t_sample gen_32 = expr_30;
			t_sample gen_42 = gen_32;
			t_sample add_12 = (gen_32 + ((t_sample)0.1));
			__m_count_99 = (((int)0) ? 0 : (fixdenorm(__m_count_99 + add_12)));
			int carry_100 = 0;
			if ((((int)0) != 0)) {
				__m_count_99 = 0;
				__m_carry_101 = 0;
				
			} else if (((((int)48000) > 0) && (__m_count_99 >= ((int)48000)))) {
				int wraps_102 = (__m_count_99 / ((int)48000));
				__m_carry_101 = (__m_carry_101 + wraps_102);
				__m_count_99 = (__m_count_99 - (wraps_102 * ((int)48000)));
				carry_100 = 1;
				
			};
			t_sample counter_14 = __m_count_99;
			int counter_15 = carry_100;
			int counter_16 = __m_carry_101;
			if ((((m_count_48 == ((int)0)) || __m_change_103(size_37)) || m_clear_50)) {
				m_count_48 = size_37;
				m_clear_50 = ((int)0);
				
			};
			if (counter_15) {
				t_sample r_34 = floor((fabs(noise()) * m_count_48));
				int urn_dim = m_urn_53.dim;
				int urn_channels = m_urn_53.channels;
				int index_trunc_104 = fixnan(floor(r_34));
				bool index_ignore_105 = ((index_trunc_104 >= urn_dim) || (index_trunc_104 < 0));
				// samples urn channel 1;
				m_value_47 = (index_ignore_105 ? 0 : m_urn_53.read(index_trunc_104, 0));
				m_count_48 = (m_count_48 - ((int)1));
				int index_trunc_106 = fixnan(floor(r_34));
				bool index_ignore_107 = ((index_trunc_106 >= urn_dim) || (index_trunc_106 < 0));
				if ((!index_ignore_107)) {
					m_urn_53.write(m_count_48, index_trunc_106, 0);
					
				};
				
			};
			t_sample expr_20 = m_value_47;
			t_sample gen_22 = expr_20;
			t_sample sub_1676 = (gen_22 - ((int)1));
			t_sample scale_1673 = ((safepow((sub_1676 * ((t_sample)0.0038610038610039)), ((int)1)) * ((t_sample)-6.98)) + ((int)7));
			t_sample scale_11 = scale_1673;
			t_sample mul_10 = (scale_11 * scale_1);
			t_sample history_9_next_41 = fixdenorm(mul_10);
			t_sample add_4 = (gen_42 + ((int)1));
			t_sample choice_108 = int(add_4);
			t_sample selector_8 = ((choice_108 >= 3) ? ((int)2) : ((choice_108 >= 2) ? ((int)1) : ((choice_108 >= 1) ? ((t_sample)0.5) : 0)));
			t_sample selector_3 = ((choice_109 >= 2) ? selector_8 : ((choice_109 >= 1) ? Potspeed_76 : 0));
			t_sample tap_101 = m_delay_46.read_step(((int)24000));
			int eq_102 = (m_time_64 == tap_101);
			__m_latch_112 = ((eq_102 != 0) ? m_time_64 : __m_latch_112);
			t_sample latch_99 = __m_latch_112;
			t_sample mstosamps_103 = (latch_99 * (samplerate * 0.001));
			t_sample time_120 = mstosamps_103;
			t_sample mul_229 = (time_120 * ((t_sample)0.419));
			t_sample sub_234 = (counter_237 - mul_229);
			t_sample sub_235 = (mul_229 - counter_237);
			t_sample selector_233 = ((choice_113 >= 2) ? sub_235 : ((choice_113 >= 1) ? sub_234 : 0));
			int index_trunc_114 = fixnan(floor(selector_233));
			double index_fract_115 = (selector_233 - index_trunc_114);
			int index_trunc_116 = (index_trunc_114 + 1);
			int index_wrap_117 = ((index_trunc_114 < 0) ? ((delay3_dim - 1) + ((index_trunc_114 + 1) % delay3_dim)) : (index_trunc_114 % delay3_dim));
			int index_wrap_118 = ((index_trunc_116 < 0) ? ((delay3_dim - 1) + ((index_trunc_116 + 1) % delay3_dim)) : (index_trunc_116 % delay3_dim));
			// samples delay3 channel 1;
			double read_delay_119 = m_delay_60.read(index_wrap_117, 0);
			double read_delay_120 = m_delay_60.read(index_wrap_118, 0);
			double readinterp_121 = linear_interp(index_fract_115, read_delay_119, read_delay_120);
			t_sample sample_delay_240 = readinterp_121;
			t_sample index_delay_241 = selector_233;
			t_sample clamp_324 = ((sample_delay_240 <= min_122) ? min_122 : ((sample_delay_240 >= ((int)1)) ? ((int)1) : sample_delay_240));
			t_sample mul_112 = (clamp_324 * mul_98);
			t_sample mul_323 = (clamp_324 * fdback_61);
			t_sample mul_108 = (clamp_324 * ((t_sample)0.45));
			t_sample mul_109 = (double_107 * mul_108);
			t_sample mul_300 = (mul_109 * expr_306);
			t_sample mul_297 = (m_history_43 * expr_307);
			t_sample mul_295 = (m_history_45 * expr_308);
			t_sample mul_291 = (m_history_44 * expr_310);
			t_sample mul_293 = (m_history_42 * expr_309);
			t_sample sub_299 = (((mul_295 + mul_297) + mul_300) - (mul_293 + mul_291));
			t_sample gen_305 = sub_299;
			t_sample history_296_next_301 = fixdenorm(m_history_43);
			t_sample history_292_next_302 = fixdenorm(m_history_42);
			t_sample history_298_next_303 = fixdenorm(mul_109);
			t_sample history_294_next_304 = fixdenorm(sub_299);
			t_sample gen_311 = gen_305;
			t_sample mul_272 = (gen_311 * expr_278);
			t_sample mul_269 = (m_history_39 * expr_279);
			t_sample mul_267 = (m_history_40 * expr_280);
			t_sample mul_263 = (m_history_41 * expr_282);
			t_sample mul_265 = (m_history_38 * expr_281);
			t_sample sub_271 = (((mul_267 + mul_269) + mul_272) - (mul_265 + mul_263));
			t_sample gen_277 = sub_271;
			t_sample history_264_next_273 = fixdenorm(m_history_38);
			t_sample history_268_next_274 = fixdenorm(m_history_39);
			t_sample history_270_next_275 = fixdenorm(gen_311);
			t_sample history_266_next_276 = fixdenorm(sub_271);
			t_sample gen_283 = gen_277;
			t_sample gen_321 = gen_283;
			t_sample selector_244 = ((choice_125 >= 2) ? gen_321 : ((choice_125 >= 1) ? mul_109 : 0));
			t_sample time_77 = time_120;
			t_sample delta_91 = __m_delta_126(tap_59);
			__m_latch_127 = ((delta_91 != 0) ? m_history_37 : __m_latch_127);
			t_sample latch_86 = __m_latch_127;
			__m_latch_128 = ((delta_91 != 0) ? tap_59 : __m_latch_128);
			t_sample latch_88 = __m_latch_128;
			t_sample plusequals_90 = __m_pluseq_129.post(((int)1), delta_91, 0);
			t_sample rdiv_81 = safediv(((int)1), time_77);
			__m_latch_130 = ((delta_91 != 0) ? rdiv_81 : __m_latch_130);
			t_sample latch_85 = __m_latch_130;
			t_sample mul_89 = (plusequals_90 * latch_85);
			t_sample clamp_87 = ((mul_89 <= ((int)0)) ? ((int)0) : ((mul_89 >= ((int)1)) ? ((int)1) : mul_89));
			t_sample anon_92 = linear_interp(clamp_87, latch_86, latch_88);
			t_sample gen_94 = anon_92;
			t_sample history_82_next_93 = fixdenorm(anon_92);
			t_sample sub_1688 = (gen_94 - ((int)1));
			t_sample scale_1685 = ((safepow((sub_1688 * ((t_sample)-1)), ((int)1)) * ((int)1)) + ((int)0));
			t_sample scale_80 = scale_1685;
			t_sample fade_64 = scale_80;
			int eq_79 = (scale_80 == ((int)0));
			int add_78 = (eq_79 + ((int)1));
			int choice_131 = add_78;
			t_sample selector_75 = ((choice_131 >= 2) ? ((int)1) : ((choice_131 >= 1) ? selector_3 : 0));
			t_sample speed_444 = selector_75;
			__m_count_132 = (((int)0) ? 0 : (fixdenorm(__m_count_132 + speed_444)));
			int carry_133 = 0;
			if ((((int)0) != 0)) {
				__m_count_132 = 0;
				__m_carry_134 = 0;
				
			} else if (((dim_434 > 0) && (__m_count_132 >= dim_434))) {
				int wraps_135 = (__m_count_132 / dim_434);
				__m_carry_134 = (__m_carry_134 + wraps_135);
				__m_count_132 = (__m_count_132 - (wraps_135 * dim_434));
				carry_133 = 1;
				
			};
			t_sample counter_435 = __m_count_132;
			int counter_436 = carry_133;
			int counter_437 = __m_carry_134;
			int index_trunc_136 = fixnan(floor(counter_435));
			bool index_ignore_137 = ((index_trunc_136 >= delay1_dim) || (index_trunc_136 < 0));
			if ((!index_ignore_137)) {
				m_delay_72.write(add_441, index_trunc_136, 0);
				
			};
			t_sample speed_345 = speed_444;
			__m_count_138 = (((int)0) ? 0 : (fixdenorm(__m_count_138 + speed_345)));
			int carry_139 = 0;
			if ((((int)0) != 0)) {
				__m_count_138 = 0;
				__m_carry_140 = 0;
				
			} else if (((dim_336 > 0) && (__m_count_138 >= dim_336))) {
				int wraps_141 = (__m_count_138 / dim_336);
				__m_carry_140 = (__m_carry_140 + wraps_141);
				__m_count_138 = (__m_count_138 - (wraps_141 * dim_336));
				carry_139 = 1;
				
			};
			t_sample counter_337 = __m_count_138;
			int counter_338 = carry_139;
			int counter_339 = __m_carry_140;
			int index_trunc_142 = fixnan(floor(counter_337));
			bool index_ignore_143 = ((index_trunc_142 >= delay2_dim) || (index_trunc_142 < 0));
			if ((!index_ignore_143)) {
				m_delay_59.write(add_343, index_trunc_142, 0);
				
			};
			t_sample time_427 = time_120;
			t_sample sub_432 = (counter_435 - time_427);
			t_sample sub_433 = (time_427 - counter_435);
			t_sample selector_431 = ((choice_144 >= 2) ? sub_433 : ((choice_144 >= 1) ? sub_432 : 0));
			int index_trunc_145 = fixnan(floor(selector_431));
			double index_fract_146 = (selector_431 - index_trunc_145);
			int index_trunc_147 = (index_trunc_145 + 1);
			int index_wrap_148 = ((index_trunc_145 < 0) ? ((delay1_dim - 1) + ((index_trunc_145 + 1) % delay1_dim)) : (index_trunc_145 % delay1_dim));
			int index_wrap_149 = ((index_trunc_147 < 0) ? ((delay1_dim - 1) + ((index_trunc_147 + 1) % delay1_dim)) : (index_trunc_147 % delay1_dim));
			// samples delay1 channel 1;
			double read_delay_150 = m_delay_72.read(index_wrap_148, 0);
			double read_delay_151 = m_delay_72.read(index_wrap_149, 0);
			double readinterp_152 = linear_interp(index_fract_146, read_delay_150, read_delay_151);
			t_sample sample_delay_438 = readinterp_152;
			t_sample index_delay_439 = selector_431;
			t_sample clamp_538 = ((sample_delay_438 <= min_153) ? min_153 : ((sample_delay_438 >= ((int)1)) ? ((int)1) : sample_delay_438));
			t_sample mul_537 = (clamp_538 * fdback_63);
			t_sample mul_128 = (clamp_538 * crossfeed_126);
			t_sample mix_1689 = (clamp_538 + (((t_sample)0.5) * (selector_244 - clamp_538)));
			t_sample mix_326 = mix_1689;
			t_sample mul_514 = (mix_326 * expr_520);
			t_sample mul_511 = (m_history_34 * expr_521);
			t_sample mul_509 = (m_history_35 * expr_522);
			t_sample mul_505 = (m_history_36 * expr_524);
			t_sample mul_507 = (m_history_33 * expr_523);
			t_sample sub_513 = (((mul_509 + mul_511) + mul_514) - (mul_507 + mul_505));
			t_sample gen_519 = sub_513;
			t_sample history_506_next_515 = fixdenorm(m_history_33);
			t_sample history_510_next_516 = fixdenorm(m_history_34);
			t_sample history_512_next_517 = fixdenorm(mix_326);
			t_sample history_508_next_518 = fixdenorm(sub_513);
			t_sample gen_525 = gen_519;
			t_sample mul_486 = (gen_525 * expr_492);
			t_sample mul_483 = (m_history_30 * expr_493);
			t_sample mul_481 = (m_history_32 * expr_494);
			t_sample mul_477 = (m_history_31 * expr_496);
			t_sample mul_479 = (m_history_29 * expr_495);
			t_sample sub_485 = (((mul_481 + mul_483) + mul_486) - (mul_479 + mul_477));
			t_sample gen_491 = sub_485;
			t_sample history_482_next_487 = fixdenorm(m_history_30);
			t_sample history_478_next_488 = fixdenorm(m_history_29);
			t_sample history_484_next_489 = fixdenorm(gen_525);
			t_sample history_480_next_490 = fixdenorm(sub_485);
			t_sample selector_442 = ((choice_156 >= 2) ? gen_491 : ((choice_156 >= 1) ? mix_326 : 0));
			t_sample clamp_51 = ((selector_442 <= min_157) ? min_157 : ((selector_442 >= ((int)1)) ? ((int)1) : selector_442));
			t_sample mul_66 = (clamp_51 * fade_64);
			t_sample mix_1698 = (in1 + (m_mix_66 * (mul_66 - in1)));
			t_sample out1 = mix_1698;
			t_sample time_121 = time_120;
			t_sample mul_329 = (time_121 * ((t_sample)0.881));
			t_sample sub_334 = (counter_337 - mul_329);
			t_sample sub_335 = (mul_329 - counter_337);
			t_sample selector_333 = ((choice_158 >= 2) ? sub_335 : ((choice_158 >= 1) ? sub_334 : 0));
			int index_trunc_159 = fixnan(floor(selector_333));
			double index_fract_160 = (selector_333 - index_trunc_159);
			int index_trunc_161 = (index_trunc_159 + 1);
			int index_wrap_162 = ((index_trunc_159 < 0) ? ((delay2_dim - 1) + ((index_trunc_159 + 1) % delay2_dim)) : (index_trunc_159 % delay2_dim));
			int index_wrap_163 = ((index_trunc_161 < 0) ? ((delay2_dim - 1) + ((index_trunc_161 + 1) % delay2_dim)) : (index_trunc_161 % delay2_dim));
			// samples delay2 channel 1;
			double read_delay_164 = m_delay_59.read(index_wrap_162, 0);
			double read_delay_165 = m_delay_59.read(index_wrap_163, 0);
			double readinterp_166 = linear_interp(index_fract_160, read_delay_164, read_delay_165);
			t_sample sample_delay_340 = readinterp_166;
			t_sample index_delay_341 = selector_333;
			t_sample clamp_424 = ((sample_delay_340 <= min_167) ? min_167 : ((sample_delay_340 >= ((int)1)) ? ((int)1) : sample_delay_340));
			t_sample mul_118 = (clamp_424 * crossfeed_116);
			t_sample mul_423 = (clamp_424 * fdback_62);
			t_sample time_119 = time_120;
			t_sample mul_131 = (time_119 * ((t_sample)0.179));
			t_sample sub_136 = (counter_139 - mul_131);
			t_sample sub_137 = (mul_131 - counter_139);
			t_sample selector_135 = ((choice_168 >= 2) ? sub_137 : ((choice_168 >= 1) ? sub_136 : 0));
			int index_trunc_169 = fixnan(floor(selector_135));
			double index_fract_170 = (selector_135 - index_trunc_169);
			int index_trunc_171 = (index_trunc_169 + 1);
			int index_wrap_172 = ((index_trunc_169 < 0) ? ((delay4_dim - 1) + ((index_trunc_169 + 1) % delay4_dim)) : (index_trunc_169 % delay4_dim));
			int index_wrap_173 = ((index_trunc_171 < 0) ? ((delay4_dim - 1) + ((index_trunc_171 + 1) % delay4_dim)) : (index_trunc_171 % delay4_dim));
			// samples delay4 channel 1;
			double read_delay_174 = m_delay_58.read(index_wrap_172, 0);
			double read_delay_175 = m_delay_58.read(index_wrap_173, 0);
			double readinterp_176 = linear_interp(index_fract_170, read_delay_174, read_delay_175);
			t_sample sample_delay_142 = readinterp_176;
			t_sample index_delay_143 = selector_135;
			t_sample clamp_226 = ((sample_delay_142 <= min_177) ? min_177 : ((sample_delay_142 >= ((int)1)) ? ((int)1) : sample_delay_142));
			t_sample mul_115 = (clamp_226 * mul_97);
			t_sample mul_225 = (clamp_226 * fdback_60);
			t_sample mul_105 = (clamp_226 * ((t_sample)0.45));
			t_sample mul_106 = (double_104 * mul_105);
			t_sample mul_202 = (mul_106 * expr_208);
			t_sample mul_199 = (m_history_26 * expr_209);
			t_sample mul_197 = (m_history_27 * expr_210);
			t_sample mul_193 = (m_history_28 * expr_212);
			t_sample mul_195 = (m_history_25 * expr_211);
			t_sample sub_201 = (((mul_197 + mul_199) + mul_202) - (mul_195 + mul_193));
			t_sample gen_207 = sub_201;
			t_sample history_194_next_203 = fixdenorm(m_history_25);
			t_sample history_198_next_204 = fixdenorm(m_history_26);
			t_sample history_200_next_205 = fixdenorm(mul_106);
			t_sample history_196_next_206 = fixdenorm(sub_201);
			t_sample gen_213 = gen_207;
			t_sample mul_174 = (gen_213 * expr_180);
			t_sample mul_171 = (m_history_22 * expr_181);
			t_sample mul_169 = (m_history_23 * expr_182);
			t_sample mul_165 = (m_history_24 * expr_184);
			t_sample mul_167 = (m_history_21 * expr_183);
			t_sample sub_173 = (((mul_169 + mul_171) + mul_174) - (mul_167 + mul_165));
			t_sample gen_179 = sub_173;
			t_sample history_166_next_175 = fixdenorm(m_history_21);
			t_sample history_170_next_176 = fixdenorm(m_history_22);
			t_sample history_172_next_177 = fixdenorm(gen_213);
			t_sample history_168_next_178 = fixdenorm(sub_173);
			t_sample gen_185 = gen_179;
			t_sample gen_223 = gen_185;
			t_sample selector_146 = ((choice_180 >= 2) ? gen_223 : ((choice_180 >= 1) ? mul_106 : 0));
			t_sample mix_1707 = (clamp_424 + (((t_sample)0.5) * (selector_146 - clamp_424)));
			t_sample mix_325 = mix_1707;
			t_sample mul_400 = (mix_325 * expr_406);
			t_sample mul_397 = (m_history_18 * expr_407);
			t_sample mul_395 = (m_history_20 * expr_408);
			t_sample mul_391 = (m_history_19 * expr_410);
			t_sample mul_393 = (m_history_17 * expr_409);
			t_sample sub_399 = (((mul_395 + mul_397) + mul_400) - (mul_393 + mul_391));
			t_sample gen_405 = sub_399;
			t_sample history_396_next_401 = fixdenorm(m_history_18);
			t_sample history_392_next_402 = fixdenorm(m_history_17);
			t_sample history_398_next_403 = fixdenorm(mix_325);
			t_sample history_394_next_404 = fixdenorm(sub_399);
			t_sample gen_411 = gen_405;
			t_sample mul_372 = (gen_411 * expr_378);
			t_sample mul_369 = (m_history_14 * expr_379);
			t_sample mul_367 = (m_history_15 * expr_380);
			t_sample mul_363 = (m_history_16 * expr_382);
			t_sample mul_365 = (m_history_13 * expr_381);
			t_sample sub_371 = (((mul_367 + mul_369) + mul_372) - (mul_365 + mul_363));
			t_sample gen_377 = sub_371;
			t_sample history_364_next_373 = fixdenorm(m_history_13);
			t_sample history_368_next_374 = fixdenorm(m_history_14);
			t_sample history_370_next_375 = fixdenorm(gen_411);
			t_sample history_366_next_376 = fixdenorm(sub_371);
			t_sample selector_344 = ((choice_183 >= 2) ? gen_377 : ((choice_183 >= 1) ? mix_325 : 0));
			t_sample clamp_50 = ((selector_344 <= min_184) ? min_184 : ((selector_344 >= ((int)1)) ? ((int)1) : selector_344));
			t_sample mul_65 = (clamp_50 * fade_64);
			t_sample mix_1716 = (in2 + (m_mix_66 * (mul_65 - in2)));
			t_sample out2 = mix_1716;
			t_sample history_342_next_573 = fixdenorm(m_history_3);
			t_sample history_144_next_574 = fixdenorm(m_history_1);
			t_sample history_440_next_575 = fixdenorm(m_history_6);
			t_sample history_242_next_576 = fixdenorm(m_history_7);
			t_sample history_111_next_577 = fixdenorm(mul_112);
			t_sample history_322_next_578 = fixdenorm(mul_323);
			t_sample history_536_next_579 = fixdenorm(mul_537);
			t_sample history_127_next_580 = fixdenorm(mul_128);
			t_sample history_117_next_581 = fixdenorm(mul_118);
			t_sample history_422_next_582 = fixdenorm(mul_423);
			t_sample history_114_next_583 = fixdenorm(mul_115);
			t_sample history_224_next_584 = fixdenorm(mul_225);
			m_delay_55.write(m_reset_61);
			m_history_49 = history_9_next_41;
			m_delay_46.write(m_time_64);
			m_history_45 = history_296_next_301;
			m_history_38 = history_266_next_276;
			m_history_39 = history_270_next_275;
			m_history_40 = history_268_next_274;
			m_history_41 = history_264_next_273;
			m_history_42 = history_294_next_304;
			m_history_43 = history_298_next_303;
			m_history_44 = history_292_next_302;
			m_history_37 = history_82_next_93;
			m_history_36 = history_506_next_515;
			m_history_29 = history_480_next_490;
			m_history_30 = history_484_next_489;
			m_history_31 = history_478_next_488;
			m_history_32 = history_482_next_487;
			m_history_33 = history_508_next_518;
			m_history_34 = history_512_next_517;
			m_history_35 = history_510_next_516;
			m_history_28 = history_194_next_203;
			m_history_21 = history_168_next_178;
			m_history_22 = history_172_next_177;
			m_history_23 = history_170_next_176;
			m_history_24 = history_166_next_175;
			m_history_25 = history_196_next_206;
			m_history_26 = history_200_next_205;
			m_history_27 = history_198_next_204;
			m_history_20 = history_396_next_401;
			m_history_13 = history_366_next_376;
			m_history_14 = history_370_next_375;
			m_history_15 = history_368_next_374;
			m_history_16 = history_364_next_373;
			m_history_17 = history_394_next_404;
			m_history_18 = history_398_next_403;
			m_history_19 = history_392_next_402;
			m_history_12 = history_342_next_573;
			m_history_11 = history_144_next_574;
			m_history_10 = history_440_next_575;
			m_history_9 = history_242_next_576;
			m_history_8 = history_111_next_577;
			m_history_7 = history_322_next_578;
			m_history_6 = history_536_next_579;
			m_history_5 = history_127_next_580;
			m_history_4 = history_117_next_581;
			m_history_3 = history_422_next_582;
			m_history_2 = history_114_next_583;
			m_history_1 = history_224_next_584;
			m_delay_46.step();
			m_delay_55.step();
			// assign results to output buffer;
			(*(__out1++)) = out1;
			(*(__out2++)) = out2;
			
		};
		return __exception;
		
	};
	inline void set_urn(void * _value) {
		m_urn_53.setbuffer(_value);
	};
	inline void set_crossfeed(t_param _value) {
		m_crossfeed_56 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_RandSpeed(t_param _value) {
		m_RandSpeed_57 = (_value < 0.01 ? 0.01 : (_value > 3 ? 3 : _value));
	};
	inline void set_delay4(void * _value) {
		m_delay_58.setbuffer(_value);
	};
	inline void set_delay2(void * _value) {
		m_delay_59.setbuffer(_value);
	};
	inline void set_delay3(void * _value) {
		m_delay_60.setbuffer(_value);
	};
	inline void set_reset(t_param _value) {
		m_reset_61 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_reverse(t_param _value) {
		m_reverse_62 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_RandSpdOn(t_param _value) {
		m_RandSpdOn_63 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_time(t_param _value) {
		m_time_64 = (_value < 100 ? 100 : (_value > 10000 ? 10000 : _value));
	};
	inline void set_REC(t_param _value) {
		m_REC_65 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_mix(t_param _value) {
		m_mix_66 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_speed(t_param _value) {
		m_speed_67 = (_value < 0.5 ? 0.5 : (_value > 2 ? 2 : _value));
	};
	inline void set_Filter(t_param _value) {
		m_Filter_68 = (_value < -100 ? -100 : (_value > 100 ? 100 : _value));
	};
	inline void set_feedback(t_param _value) {
		m_feedback_69 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_Filter_On(t_param _value) {
		m_Filter_On_70 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_double(t_param _value) {
		m_double_71 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_delay1(void * _value) {
		m_delay_72.setbuffer(_value);
	};
	
} State;


///
///	Configuration for the genlib API
///

/// Number of signal inputs and outputs

int gen_kernel_numins = 2;
int gen_kernel_numouts = 2;

int num_inputs() { return gen_kernel_numins; }
int num_outputs() { return gen_kernel_numouts; }
int num_params() { return 18; }

/// Assistive lables for the signal inputs and outputs

const char *gen_kernel_innames[] = { "in1", "in2" };
const char *gen_kernel_outnames[] = { "out1", "out2" };

/// Invoke the signal process of a State object

int perform(CommonState *cself, t_sample **ins, long numins, t_sample **outs, long numouts, long n) {
	State* self = (State *)cself;
	return self->perform(ins, outs, n);
}

/// Reset all parameters and stateful operators of a State object

void reset(CommonState *cself) {
	State* self = (State *)cself;
	self->reset(cself->sr, cself->vs);
}

/// Set a parameter of a State object

void setparameter(CommonState *cself, long index, t_param value, void *ref) {
	State *self = (State *)cself;
	switch (index) {
		case 0: self->set_Filter(value); break;
		case 1: self->set_Filter_On(value); break;
		case 2: self->set_REC(value); break;
		case 3: self->set_RandSpdOn(value); break;
		case 4: self->set_RandSpeed(value); break;
		case 5: self->set_crossfeed(value); break;
		case 6: self->set_delay1(ref); break;
		case 7: self->set_delay2(ref); break;
		case 8: self->set_delay3(ref); break;
		case 9: self->set_delay4(ref); break;
		case 10: self->set_double(value); break;
		case 11: self->set_feedback(value); break;
		case 12: self->set_mix(value); break;
		case 13: self->set_reset(value); break;
		case 14: self->set_reverse(value); break;
		case 15: self->set_speed(value); break;
		case 16: self->set_time(value); break;
		case 17: self->set_urn(ref); break;
		
		default: break;
	}
}

/// Get the value of a parameter of a State object

void getparameter(CommonState *cself, long index, t_param *value) {
	State *self = (State *)cself;
	switch (index) {
		case 0: *value = self->m_Filter_68; break;
		case 1: *value = self->m_Filter_On_70; break;
		case 2: *value = self->m_REC_65; break;
		case 3: *value = self->m_RandSpdOn_63; break;
		case 4: *value = self->m_RandSpeed_57; break;
		case 5: *value = self->m_crossfeed_56; break;
		
		
		
		
		case 10: *value = self->m_double_71; break;
		case 11: *value = self->m_feedback_69; break;
		case 12: *value = self->m_mix_66; break;
		case 13: *value = self->m_reset_61; break;
		case 14: *value = self->m_reverse_62; break;
		case 15: *value = self->m_speed_67; break;
		case 16: *value = self->m_time_64; break;
		
		
		default: break;
	}
}

/// Get the name of a parameter of a State object

const char *getparametername(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].name;
	}
	return 0;
}

/// Get the minimum value of a parameter of a State object

t_param getparametermin(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].outputmin;
	}
	return 0;
}

/// Get the maximum value of a parameter of a State object

t_param getparametermax(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].outputmax;
	}
	return 0;
}

/// Get parameter of a State object has a minimum and maximum value

char getparameterhasminmax(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].hasminmax;
	}
	return 0;
}

/// Get the units of a parameter of a State object

const char *getparameterunits(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].units;
	}
	return 0;
}

/// Get the size of the state of all parameters of a State object

size_t getstatesize(CommonState *cself) {
	return genlib_getstatesize(cself, &getparameter);
}

/// Get the state of all parameters of a State object

short getstate(CommonState *cself, char *state) {
	return genlib_getstate(cself, state, &getparameter);
}

/// set the state of all parameters of a State object

short setstate(CommonState *cself, const char *state) {
	return genlib_setstate(cself, state, &setparameter);
}

/// Allocate and configure a new State object and it's internal CommonState:

void *create(t_param sr, long vs) {
	State *self = new State;
	self->reset(sr, vs);
	ParamInfo *pi;
	self->__commonstate.inputnames = gen_kernel_innames;
	self->__commonstate.outputnames = gen_kernel_outnames;
	self->__commonstate.numins = gen_kernel_numins;
	self->__commonstate.numouts = gen_kernel_numouts;
	self->__commonstate.sr = sr;
	self->__commonstate.vs = vs;
	self->__commonstate.params = (ParamInfo *)genlib_sysmem_newptr(18 * sizeof(ParamInfo));
	self->__commonstate.numparams = 18;
	// initialize parameter 0 ("m_Filter_68")
	pi = self->__commonstate.params + 0;
	pi->name = "Filter";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_Filter_68;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = -100;
	pi->outputmax = 100;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 1 ("m_Filter_On_70")
	pi = self->__commonstate.params + 1;
	pi->name = "Filter_On";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_Filter_On_70;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 2 ("m_REC_65")
	pi = self->__commonstate.params + 2;
	pi->name = "REC";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_REC_65;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 3 ("m_RandSpdOn_63")
	pi = self->__commonstate.params + 3;
	pi->name = "RandSpdOn";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_RandSpdOn_63;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 4 ("m_RandSpeed_57")
	pi = self->__commonstate.params + 4;
	pi->name = "RandSpeed";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_RandSpeed_57;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0.01;
	pi->outputmax = 3;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 5 ("m_crossfeed_56")
	pi = self->__commonstate.params + 5;
	pi->name = "crossfeed";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_crossfeed_56;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 6 ("m_delay_72")
	pi = self->__commonstate.params + 6;
	pi->name = "delay1";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 7 ("m_delay_59")
	pi = self->__commonstate.params + 7;
	pi->name = "delay2";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 8 ("m_delay_60")
	pi = self->__commonstate.params + 8;
	pi->name = "delay3";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 9 ("m_delay_58")
	pi = self->__commonstate.params + 9;
	pi->name = "delay4";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 10 ("m_double_71")
	pi = self->__commonstate.params + 10;
	pi->name = "double";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_double_71;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 11 ("m_feedback_69")
	pi = self->__commonstate.params + 11;
	pi->name = "feedback";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_feedback_69;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 12 ("m_mix_66")
	pi = self->__commonstate.params + 12;
	pi->name = "mix";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_mix_66;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 13 ("m_reset_61")
	pi = self->__commonstate.params + 13;
	pi->name = "reset";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_reset_61;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 14 ("m_reverse_62")
	pi = self->__commonstate.params + 14;
	pi->name = "reverse";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_reverse_62;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 15 ("m_speed_67")
	pi = self->__commonstate.params + 15;
	pi->name = "speed";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_speed_67;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0.5;
	pi->outputmax = 2;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 16 ("m_time_64")
	pi = self->__commonstate.params + 16;
	pi->name = "time";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_time_64;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 100;
	pi->outputmax = 10000;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 17 ("m_urn_53")
	pi = self->__commonstate.params + 17;
	pi->name = "urn";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	
	return self;
}

/// Release all resources and memory used by a State object:

void destroy(CommonState *cself) {
	State *self = (State *)cself;
	genlib_sysmem_freeptr(cself->params);
		
	delete self;
}


} // gen_exported::
