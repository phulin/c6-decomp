#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
namespace GameCore::Congress {
inline bool Discussion::IsDiscussionAvailable(DiscussionTypes type) const {
    return std::find(vPossibleDiscussions.begin(), vPossibleDiscussions.end(), type) != vPossibleDiscussions.end();
}
}
namespace GameCore::Congress {
inline CongressPolicyTypes Discussion::GetPolicyType() const { return CongressPolicyTypes::DISCUSSION; }
}
namespace GameCore::Congress {
inline void Discussion::LogOptionsChosen(Interfaces::ILogFile1*, PlayerTypes, int, int) {}
}
