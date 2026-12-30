#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"

#include <cassert>
#include <limits>

int main() {
    using FP = FixedPointT<8>;
    FP x(-1.5f);
    assert(x.GetRaw() == -384 && x.AsInt() == -2);
    assert(x.Floor() == -2 && x.Ceil() == -1 && x.Round() == -1);
    FP fraction;
    for (int whole = -2; whole <= 2; ++whole) {
        for (int part = 0; part < 256; ++part) {
            fraction.SetRaw(whole * 256 + part);
            assert(fraction.Round() == whole + (part >= 128));
        }
    }
    assert(FP(-0.1f).GetRaw() == -26);
    assert(FP(0.1f).GetRaw() == 25);
    assert(FP(2147483648.0f).GetRaw() == 0);
    assert(FP(std::numeric_limits<float>::max()).GetRaw() == 0);
    assert(FP(std::numeric_limits<float>::lowest()).GetRaw() == 0);
    assert(FP(0x1.fffffep-1f).GetRaw() == 255);
    assert(FP(-0x1p-9f).GetRaw() == -1);
    assert(x.Abs() == FP(1.5f) && (-x).IsPositive());
    assert(x.AsFloat() == -1.5f && FP(1.5f).Abs().AsFloat() == 1.5f);
    assert((x * FP(0.5f)).GetRaw() == -192);
    assert((x / FP(4)).GetRaw() == -96);
    assert((x += FP(2)) == FP(0.5f));
    assert((x *= FP(-6)) == FP(-3));
    assert((x /= FP(2)) == FP(-1.5f));
    assert((x -= FP(0.5f)) == FP(-2));
    assert(x.ScaleByPercentage(FP(25), nullptr) == FP(-0.5f));
    assert(x.ScaleByPercentageInvertedClamped(FP(25), nullptr) == FP(-8));
    assert(x.ScaleByPercentageInvertedClamped(FP(0), nullptr) == x);
    bool overflow = false;
    FP high, low, unit;
    high.SetRaw(INT32_MAX);
    low.SetRaw(INT32_MIN);
    unit.SetRaw(1);
    assert(high + unit == low && low - unit == high);
    assert(high.AddClamped(low, &overflow).GetRaw() == -1 && !overflow);
    assert(low.AddClamped(high, &overflow).GetRaw() == -1 && !overflow);
    assert(FP(0).AddClamped(low, &overflow) == low && !overflow);
    assert(high.AddClamped(unit, &overflow) == high && overflow);
    overflow = false;
    assert(low.AddClamped(-unit, &overflow) == low && overflow);
    overflow = false;
    assert(high.ScaleByPercentageClamped(FP(200), &overflow) == high && overflow);
    assert(high.ScaleByPercentage(FP(200), nullptr).GetRaw() == -2);
    overflow = false;
    assert(low.ScaleByPercentageInvertedClamped(FP(0), &overflow) == low && !overflow);
    assert(low.ScaleByPercentageInvertedClamped(FP(50), &overflow) == low && overflow);
    overflow = false;
    assert(low.ScaleByPercentageClamped(FP(-200), &overflow) == high && overflow);
    assert(Platform::Min(high, low) == low && Platform::Max(low, high) == high);
    GameCore::Optional<FP> floor;
    floor = FP(3);
    assert(Platform::Max(x, floor.Get()) == FP(3));
}
