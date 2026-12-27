#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

struct SettleScoreInformation {
    int PlotIndex;
    GameCore::FixedPoint Score;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > IsGoodReason;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > Title;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > Explanation;
    SettleScoreInformation();
};

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2128200
[[gnu::used]] inline SettleScoreInformation::SettleScoreInformation() = default;

} // namespace GameCore::AI
