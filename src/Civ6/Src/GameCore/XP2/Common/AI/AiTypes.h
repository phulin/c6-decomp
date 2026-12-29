#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI {

enum class BuildingPreference : int { DISFAVORED = -1, NEUTRAL = 0, FAVORED = 1, };

} // namespace GameCore::AI

namespace GameCore::AI {

enum class CityDisposition : int { OCCUPY = 0, LIBERATE_PREVIOUS_OWNER = 1, LIBERATE_ORIGINAL_OWNER = 2, RAZE = 3, REJECT = 4, };

} // namespace GameCore::AI

namespace GameCore::AI {

enum class DiplomaticPreference : int { DISFAVORED = -1, NEUTRAL = 0, FAVORED = 1, };

} // namespace GameCore::AI

namespace GameCore::AI {

enum class OffTurnProcessingStatus : int { NOT_PROCESSED = 0, PROCESSED_CONTINUE = 1, PROCESSED_STOP = 2, };

} // namespace GameCore::AI

namespace GameCore::AI {

enum class InitializationState : int { UNINITIALIZED = 0, INITIALIZING = 1, INITIALIZED = 2, UNINITIALIZING = 3, };

} // namespace GameCore::AI

namespace GameCore::AI {

using ShouldContinueFunction = std::function<GameCore::AI::OffTurnProcessingStatus ()>;

} // namespace GameCore::AI

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI {

struct TriggeredTreeInfo {
    ::String::Basic TreeName;
    ::String::Basic OpName;
    int Priority;
    // XP2 declaration 0x21036b0
    TriggeredTreeInfo();
};

} // namespace GameCore::AI

namespace GameCore::AI { struct TriggeredTreeInfo; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

using TriggeredTreeVector = ::Types::Vector<GameCore::AI::TriggeredTreeInfo, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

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
 inline SettleScoreInformation::SettleScoreInformation() = default;

} // namespace GameCore::AI

namespace GameCore::AI {

enum class ValueHorizon : int { SHORT = 0, STANDARD = 1, LONG = 2, UNITS = 3, NUM_HORIZONS = 4, };

} // namespace GameCore::AI
