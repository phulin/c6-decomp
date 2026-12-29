#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
inline GameCore::PlayerTypes GameCore::Congress::Resolution::GetWinningPlayer() const { return eWinningPlayer; }
namespace GameCore::Congress {
inline int Resolution::GetTotalVotes() const {
    unsigned total = 0;
    for (int votes : iPlayerVotes) total += static_cast<unsigned>(votes);
    return static_cast<int>(total);
}
}
namespace GameCore::Congress {
inline int Resolution::GetSelectedOption(PlayerTypes player) const {
    if (static_cast<uint>(player) >= 64) return -1;
    return iSelectedOption[static_cast<int>(player)];
}
}
namespace GameCore::Congress {
inline const char* Resolution::GetResolutionTypeString() const {
    return m_target ? m_target->GetResolutionTypeString() : nullptr;
}
}
namespace GameCore::Congress {
inline String::Basic Resolution::GetTargetTypeString() const {
    return m_target ? m_target->GetTargetTypeString() : String::Basic();
}
}
namespace GameCore::Congress {
inline bool Resolution::IsBiddingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}
}
