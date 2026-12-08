/*
Copyright (c) 2020 Electrosmith, Corp, Emilie Gillet

Use of this source code is governed by an MIT-style
license that can be found in the LICENSE file or at
https://opensource.org/licenses/MIT.
*/

#pragma once
#ifndef DSY_DRUM_SVF_H
#define DSY_DRUM_SVF_H

#include "Utility/dsp.h"
#ifdef __cplusplus

/** @file drumsvf.h */

namespace daisysp
{
/** @brief Linear trapezoidal (zero delay feedback) state variable filter,
        as used by the 808 drum models in Mutable Instruments Plaits
        (stmlib/dsp/filter.h).

    Internal helper of AnalogBassDrum and AnalogSnareDrum. Unlike daisysp::Svf
    it takes a true Q and has no drive, so the ring decays exponentially at the
    rate the Q asks for.
*/
class DrumSvf
{
  public:
    /** Clears the filter state */
    void Reset()
    {
        g_ = s1_ = s2_ = band_ = low_ = 0.f;
        r_ = h_ = 1.f;
    }

    /** \param f Cutoff as a fraction of the sample rate, below 0.5
        \param q Resonance as a true Q, 0.5 or above
    */
    void SetFreqQ(float f, float q)
    {
        // tan(pi * f), with the polynomial stmlib calls FREQUENCY_FAST
        const float pi3 = PI_F * PI_F * PI_F;
        const float a   = 3.260e-01f * pi3;
        const float b   = 1.823e-01f * pi3 * PI_F * PI_F;
        const float f2  = f * f;
        g_              = f * (PI_F + f2 * (a + b * f2));
        r_              = 1.f / q;
        h_              = 1.f / (1.f + r_ * g_ + g_ * g_);
    }

    void Process(float in)
    {
        const float hp = (in - (r_ + g_) * s1_ - s2_) * h_;
        band_          = g_ * hp + s1_;
        s1_            = g_ * hp + band_;
        low_           = g_ * band_ + s2_;
        s2_            = g_ * band_ + low_;
    }

    float Band() const { return band_; }
    float Low() const { return low_; }

  private:
    float g_, r_, h_;
    float s1_, s2_;
    float band_, low_;
};
} // namespace daisysp
#endif
#endif
